package cn.cms.printer;

import android.bluetooth.*;
import android.bluetooth.le.*;
import android.content.*;
import android.os.*;
import java.io.*;
import java.security.SecureRandom;
import java.util.*;
import java.util.concurrent.*;
import java.util.concurrent.atomic.AtomicBoolean;

/** 仅对接CMS32W41x官方serial示例：FEF0 / FEF1通知 / FEF2写入，不使用FEF3 AT通道。 */
@SuppressWarnings("deprecation")
public final class BlePrinter {
    public interface Listener {
        void status(String message);
        void found(List<ScanDevice> devices);
        void scanning(boolean active);
        void connection(boolean ready);
        void authenticationRequired(BluetoothDevice device);
        void progress(int done, int total);
        void finished(String error);
    }
    public static final UUID SERVICE = UUID.fromString("0000fef0-0000-1000-8000-00805f9b34fb");
    public static final UUID NOTIFY = UUID.fromString("0000fef1-0000-1000-8000-00805f9b34fb");
    public static final UUID WRITE = UUID.fromString("0000fef2-0000-1000-8000-00805f9b34fb");
    private static final UUID CCCD = UUID.fromString("00002902-0000-1000-8000-00805f9b34fb");
    private static final int REQUESTED_MTU = 247;
    private static final int MODULE_WRITE_LIMIT = 248; // 与CMS32W41x FEF2属性缓冲区一致
    private final Context context;
    private final Listener listener;
    private final Handler main = new Handler(Looper.getMainLooper());
    private final ExecutorService worker = Executors.newSingleThreadExecutor();
    private final BluetoothAdapter adapter;
    private volatile BluetoothGatt gatt;
    private volatile BluetoothGattCharacteristic tx;
    private volatile boolean ready, cancel, disposed;
    private volatile int negotiatedMtu = 23, writePayload = 20;
    // 连接状态及阶段计时由主线程更新；发送线程仅等候本连接的可选 MTU 操作。
    private BluetoothDevice target;
    private BluetoothLeScanner retryScanner;
    private ScanCallback retryScan;
    private boolean linkUp;
    private boolean serviceRefreshed;
    private int attempt;
    private long started, stageStarted;
    private String stage = "";
    private Runnable deadline;
    private Runnable discoverTask;
    private volatile CountDownLatch mtuGate;
    private final ArrayDeque<String> history = new ArrayDeque<>();
    public String connectionLog() { return android.text.TextUtils.join("\n", history); }
    public boolean linked() { return linkUp; }
    private void record(String event) {
        long now = SystemClock.elapsedRealtime();
        String line = "#" + attempt + "  +" + (now - started) + " ms  " + stage + " (" +
            (now - stageStarted) + " ms)  " + event;
        if (history.size() >= 100) history.removeFirst();
        history.addLast(line);
        android.util.Log.i("CMSPrinterBLE", line);
    }
    private void enter(String name) { stage = name; stageStarted = SystemClock.elapsedRealtime(); }
    private void cancelDeadline() {
        if (deadline != null) main.removeCallbacks(deadline);
        deadline = null;
        if (discoverTask != null) main.removeCallbacks(discoverTask);
        discoverTask = null;
    }
    private void expect(String name, int timeout) {
        cancelDeadline(); enter(name);
        deadline = () -> fail("等待回调超时", -1, !linkUp);
        main.postDelayed(deadline, timeout);
    }
    private final AtomicBoolean busy = new AtomicBoolean();
    private volatile CountDownLatch writeLatch;
    private volatile int writeStatus;
    private final LinkedBlockingQueue<PrintProtocol.Ack> acks = new LinkedBlockingQueue<>(32);
    private final PrintProtocol.AckParser ackParser = new PrintProtocol.AckParser();
    private static final long SCAN_DURATION_MS = 8000L;
    private static final long SCAN_REFRESH_MS = 400L;
    public static final class ScanDevice {
        public final BluetoothDevice device;
        public final String address, name;
        public final int rssi;
        final long seenMs;
        ScanDevice(ScanResult result, String n) {
            device = result.getDevice(); address = device.getAddress(); name = n;
            rssi = result.getRssi(); seenMs = TimeUnit.NANOSECONDS.toMillis(result.getTimestampNanos());
        }
    }
    private final ScheduledExecutorService scanClock = Executors.newSingleThreadScheduledExecutor();
    private final Map<String, ScanResult> pendingScan = new LinkedHashMap<>();
    private final Map<String, String> scanNames = new HashMap<>();
    private BluetoothLeScanner scanner;
    private ScanCallback scanCallback;
    private ScheduledFuture<?> scanTimeout;
    private Runnable scanRefresh;
    private volatile long scanGeneration;
    private volatile boolean scanning;

    public BlePrinter(Context c, Listener l) {
        context = c.getApplicationContext(); listener = l;
        BluetoothManager manager = (BluetoothManager)c.getSystemService(Context.BLUETOOTH_SERVICE);
        adapter = manager == null ? null : manager.getAdapter();
    }
    public BluetoothAdapter adapter() { return adapter; }
    public boolean ready() { return ready; }
    public boolean busy() { return busy.get(); }
    public boolean scanning() { return scanning; }
    private void message(String s) { main.post(() -> { if (!disposed) listener.status(s); }); }
    public void scan() {
        stopScan();
        if (adapter == null || !adapter.isEnabled()) { message("请先打开手机蓝牙"); return; }
        try {
            final BluetoothLeScanner currentScanner = adapter.getBluetoothLeScanner();
            if (currentScanner == null) { message("蓝牙尚未就绪，请稍后重试"); return; }
            final long generation = ++scanGeneration;
            final long deadline = SystemClock.elapsedRealtime() + SCAN_DURATION_MS;
            scanNames.clear();
            final ScanCallback currentCallback = new ScanCallback() {
                private void collect(ScanResult result) {
                    if (!result.isConnectable()) return;
                    if (disposed || !scanning || generation != scanGeneration || SystemClock.elapsedRealtime() >= deadline) return;
                    synchronized (pendingScan) {
                        if (generation == scanGeneration) pendingScan.put(result.getDevice().getAddress(), result);
                    }
                }
                @Override public void onScanResult(int type, ScanResult result) { collect(result); }
                @Override public void onBatchScanResults(List<ScanResult> results) { for (ScanResult r : results) collect(r); }
                @Override public void onScanFailed(int errorCode) {
                    main.post(() -> { if (generation == scanGeneration) { stopScan(); message("蓝牙扫描失败（" + errorCode + "），请稍后重试"); } });
                }
            };
            scanner = currentScanner; scanCallback = currentCallback; scanning = true;
            currentScanner.startScan(null, new ScanSettings.Builder().setScanMode(ScanSettings.SCAN_MODE_LOW_LATENCY)
                .setReportDelay(0).build(), currentCallback);
            listener.scanning(true);
            message("正在搜索附近的BLE设备，8秒后自动结束…");
            scanRefresh = new Runnable() {
                @Override public void run() {
                    if (!scanning || generation != scanGeneration || disposed) return;
                    publishScanResults(); main.postDelayed(this, SCAN_REFRESH_MS);
                }
            };
            main.postDelayed(scanRefresh, SCAN_REFRESH_MS);
            // 独立计时线程停止硬件扫描，列表更新不会拖延8秒扫描窗口。
            scanTimeout = scanClock.schedule(() -> {
                try { currentScanner.stopScan(currentCallback); } catch (Exception ignored) {}
                main.post(() -> {
                    if (generation == scanGeneration && !disposed) { stopScan(); message("搜索已结束，可按名称筛选设备或重新搜索"); }
                });
            }, SCAN_DURATION_MS, TimeUnit.MILLISECONDS);
        } catch (SecurityException | IllegalStateException e) { stopScan(); message("无法搜索，请允许附近设备权限并打开蓝牙"); }
    }
    public void stopScan() {
        scanning = false;
        scanGeneration++;
        if (scanTimeout != null) { scanTimeout.cancel(false); scanTimeout = null; }
        if (scanRefresh != null) { main.removeCallbacks(scanRefresh); scanRefresh = null; }
        if (scanner != null && scanCallback != null) { try { scanner.stopScan(scanCallback); } catch (Exception ignored) {} }
        scanner = null; scanCallback = null;
        publishScanResults();
        if (!disposed) main.post(() -> { if (!disposed) listener.scanning(scanning); });
    }
    private void publishScanResults() {
        List<ScanResult> results;
        synchronized (pendingScan) { results = new ArrayList<>(pendingScan.values()); pendingScan.clear(); }
        if (disposed || results.isEmpty()) return;
        List<ScanDevice> batch = new ArrayList<>();
        for (ScanResult r : results) {
            BluetoothDevice d = r.getDevice(); String address = d.getAddress();
            String name = r.getScanRecord() == null ? null : r.getScanRecord().getDeviceName();
            if (name == null || name.isEmpty()) name = scanNames.get(address);
            if (name == null) name = safeName(d); // 每个设备仅回查一次系统名称，避免广播触发频繁Binder调用
            scanNames.put(address, name); batch.add(new ScanDevice(r, name));
        }
        listener.found(batch);
    }
    public void pair(BluetoothDevice device) {
        try {
            if (device.getBondState() == BluetoothDevice.BOND_BONDED) { message("设备已配对，可以连接"); return; }
            message(device.createBond() ? "请在系统弹窗中完成配对；完成后点击连接" : "设备未发起配对，可直接尝试BLE连接");
        } catch (SecurityException e) { message("请允许附近设备权限"); }
    }
    public void connect(ScanDevice selected) {
        BluetoothDevice device = selected.device;
        if (busy()) { message("请先结束打印任务"); return; }
        if (device.equals(target)) return;
        stopScan(); disconnect();
        target = device; attempt = 0; started = SystemClock.elapsedRealtime();
        enter("选择设备");
        long age = Math.max(0, started - selected.seenMs);
        record(selected.name + " " + selected.address + "，RSSI " + selected.rssi + " dBm，广播距今 " + age + " ms");
        if (age > SCAN_DURATION_MS) findTarget();
        else openLink();
    }
    /** 按固定 MAC 地址直接查找并连接已收藏设备，不依赖设备名。 */
    public void connectByAddress(String address, String fallbackName) {
        if (busy()) { message("请先结束打印任务"); return; }
        if (adapter == null || !adapter.isEnabled()) { message("请先打开手机蓝牙"); return; }
        try {
            BluetoothDevice device = adapter.getRemoteDevice(address.trim().toUpperCase(Locale.ROOT));
            if (device.equals(target)) return;
            stopScan(); disconnect();
            target = device; attempt = 0; started = SystemClock.elapsedRealtime();
            enter("选择设备");
            String label = (fallbackName == null || fallbackName.trim().isEmpty()) ? safeName(device) : fallbackName.trim();
            record(label + " " + device.getAddress() + "（按地址直连）");
            findTarget();
        } catch (IllegalArgumentException | SecurityException e) {
            message("无法连接该地址，请先点击「搜索打印机」");
        }
    }
    // 仅匹配用户选中的地址；同名设备不能触发重试。先取得新的可连接广播再建链。
    private void findTarget() {
        enter("等待目标广播");
        record(target.getAddress());
        message("正在重新查找这台打印机…");
        retryScan = new ScanCallback() {
            @Override public void onScanResult(int type, ScanResult result) {
                if (retryScan != this || !result.isConnectable() || !result.getDevice().equals(target)) return;
                target = result.getDevice();
                record("再次收到可连接广播，RSSI " + result.getRssi() + " dBm");
                stopTargetScan();
                openLink();
            }
            @Override public void onScanFailed(int code) {
                if (retryScan == this) fail("目标扫描失败，scanCode=" + code, -1, false);
            }
        };
        try {
            retryScanner = adapter.getBluetoothLeScanner();
            if (retryScanner == null) { fail("扫描器不可用", -1, false); return; }
            retryScanner.startScan(Collections.singletonList(new ScanFilter.Builder()
                    .setDeviceAddress(target.getAddress()).build()),
                new ScanSettings.Builder().setScanMode(ScanSettings.SCAN_MODE_LOW_LATENCY).build(), retryScan);
            deadline = () -> fail("8 秒内未收到该地址的可连接广播", -1, false);
            main.postDelayed(deadline, SCAN_DURATION_MS);
        } catch (RuntimeException e) { fail(e.toString(), -1, false); }
    }
    private void stopTargetScan() {
        ScanCallback old = retryScan;
        retryScan = null;
        if (retryScanner != null && old != null) {
            try { retryScanner.stopScan(old); } catch (RuntimeException ignored) {}
        }
        retryScanner = null;
    }
    private void openLink() {
        attempt++;
        serviceRefreshed = false;
        expect("建立蓝牙连接", attempt == 1 ? 15000 : 35000);
        record(safeName(target));
        message("正在连接 " + safeName(target) + (attempt > 1 ? "（重试）" : "") + "…");
        try {
            gatt = target.connectGatt(context, false, callback, BluetoothDevice.TRANSPORT_LE,
                BluetoothDevice.PHY_LE_1M_MASK, main);
            if (gatt == null) fail("系统未创建 GATT 连接", -1, true);
            else record("connectGatt 已返回，等待系统状态回调");
        } catch (RuntimeException e) { fail(e.toString(), -1, false); }
    }
    private void fail(String reason, int status, boolean retryable) {
        BluetoothDevice device = target;
        boolean auth = status == BluetoothGatt.GATT_INSUFFICIENT_AUTHENTICATION ||
            status == BluetoothGatt.GATT_INSUFFICIENT_ENCRYPTION;
        String detail = stage + " · " + reason + (status >= 0 ? " (status=" + status + ")" : "");
        record(detail);
        releaseLink();
        if (retryable && !auth && attempt == 1 && device != null) {
            enter("等待重试");
            deadline = this::findTarget;
            main.postDelayed(deadline, 500);
            return;
        }
        target = null;
        message(detail);
        if (auth && device != null && !disposed) listener.authenticationRequired(device);
    }
    public static String safeName(BluetoothDevice d) {
        try { String n = d.getName(); return n == null || n.isEmpty() ? "未命名BLE设备" : n; }
        catch (SecurityException e) { return "BLE设备"; }
    }
    public void disconnect() {
        if (target != null) record("结束连接");
        target = null;
        releaseLink();
    }
    private void releaseLink() {
        cancelDeadline(); stopTargetScan(); linkUp = false; serviceRefreshed = false;
        ready = false; cancel = true; tx = null;
        CountDownLatch gate = mtuGate; mtuGate = null;
        if (gate != null) gate.countDown();
        negotiatedMtu = 23; writePayload = 20;
        BluetoothGatt old = gatt; gatt = null;
        CountDownLatch latch = writeLatch; if (latch != null) latch.countDown();
        if (old != null) { try { old.disconnect(); old.close(); } catch (Exception ignored) {} }
        main.post(() -> { if (!disposed) listener.connection(false); });
    }
    private void scheduleDiscoverServices(BluetoothGatt g, long delayMs) {
        if (discoverTask != null) main.removeCallbacks(discoverTask);
        discoverTask = () -> {
            discoverTask = null;
            if (g != gatt || disposed) return;
            try {
                if (!g.discoverServices()) fail("未能启动服务发现", -1, false);
            } catch (RuntimeException e) { fail(e.toString(), -1, false); }
        };
        main.postDelayed(discoverTask, delayMs);
    }
    private boolean refreshGattCache(BluetoothGatt g) {
        try {
            java.lang.reflect.Method refresh = g.getClass().getMethod("refresh");
            Object res = refresh.invoke(g);
            return Boolean.TRUE.equals(res);
        } catch (Throwable ignored) { return false; }
    }
    private String describeServices(BluetoothGatt g) {
        List<BluetoothGattService> services = g.getServices();
        if (services == null || services.isEmpty()) return "已发现 0 个服务";
        StringBuilder sb = new StringBuilder("已发现 ").append(services.size()).append(" 个服务: ");
        for (int i = 0; i < services.size(); i++) {
            BluetoothGattService s = services.get(i);
            if (i > 0) sb.append("; ");
            sb.append(shortUuid(s.getUuid())).append("[");
            List<BluetoothGattCharacteristic> chars = s.getCharacteristics();
            if (chars != null) {
                for (int j = 0; j < chars.size(); j++) {
                    BluetoothGattCharacteristic c = chars.get(j);
                    if (j > 0) sb.append(",");
                    sb.append(shortUuid(c.getUuid())).append(":0x").append(Integer.toHexString(c.getProperties()));
                }
            }
            sb.append("]");
        }
        return sb.toString();
    }
    private static String shortUuid(UUID u) {
        String s = u.toString().toUpperCase(Locale.ROOT);
        return s.endsWith("-0000-1000-8000-00805F9B34FB") && s.startsWith("0000") ? s.substring(4, 8) : s;
    }
    private final BluetoothGattCallback callback = new BluetoothGattCallback() {
        @Override public void onConnectionStateChange(BluetoothGatt g, int status, int state) {
            if (g != gatt) {
                if (!disposed) record("忽略已关闭连接的回调 state=" + state + " status=" + status);
                return;
            }
            record("系统回调 state=" + state + " status=" + status);
            if (status != BluetoothGatt.GATT_SUCCESS || state == BluetoothProfile.STATE_DISCONNECTED) {
                fail("蓝牙已断开", status, !linkUp && (status == 133 || status == 8 || status == 62 || status == 0)); return;
            }
            if (state == BluetoothProfile.STATE_CONNECTED) {
                record("成功 status=" + status); linkUp = true;
                listener.connection(false);
                expect("发现打印服务", 10000);
                message("正在准备打印通道…");
                scheduleDiscoverServices(g, 250);
            }
        }
        @Override public void onServicesDiscovered(BluetoothGatt g, int status) {
            if (g != gatt) return;
            if (status != BluetoothGatt.GATT_SUCCESS) { fail("读取服务失败", status, false); return; }
            BluetoothGattService service = g.getService(SERVICE);
            BluetoothGattCharacteristic rx = service == null ? null : service.getCharacteristic(NOTIFY);
            tx = service == null ? null : service.getCharacteristic(WRITE);
            if (tx == null || rx == null || (tx.getProperties() & BluetoothGattCharacteristic.PROPERTY_WRITE) == 0 ||
                (rx.getProperties() & BluetoothGattCharacteristic.PROPERTY_NOTIFY) == 0) {
                record(describeServices(g));
                if (!serviceRefreshed) {
                    serviceRefreshed = true;
                    boolean refreshed = refreshGattCache(g);
                    record("未找到 FEF0/FEF1/FEF2，刷新本机 GATT 缓存(" + refreshed + ")并延迟 450 ms 重试");
                    expect("刷新缓存重试", 10000);
                    message("正在刷新蓝牙缓存并重新连接…");
                    scheduleDiscoverServices(g, 450);
                    return;
                }
                fail("未找到 FEF0/FEF1/FEF2 打印通道", status, false); return;
            }
            record("已找到打印通道 status=" + status);
            expect("订阅 FEF1 通知", 8000);
            subscribe(g);
        }
        @Override public void onMtuChanged(BluetoothGatt g, int mtu, int status) {
            if (g != gatt) return;
            if (status == BluetoothGatt.GATT_SUCCESS && mtu >= 23) {
                negotiatedMtu = mtu;
                writePayload = Math.min(mtu - 3, MODULE_WRITE_LIMIT);
            }
            record("MTU 回调 status=" + status + "，实际 MTU " + negotiatedMtu + "，每片 " + writePayload + " 字节");
            if (mtuGate != null) { cancelDeadline(); mtuGate.countDown(); mtuGate = null; }
            if (ready) { enter("打印就绪"); if (!busy()) message(readyMessage()); }
        }
        @Override public void onDescriptorWrite(BluetoothGatt g, BluetoothGattDescriptor d, int status) {
            if (g != gatt || !d.getUuid().equals(CCCD)) return;
            if (status != BluetoothGatt.GATT_SUCCESS) { fail("通知订阅失败", status, false); return; }
            cancelDeadline();
            record("成功 status=0，打印机已就绪");
            ackParser.reset(); acks.clear();
            if (negotiatedMtu == 23) {
                enter("协商 MTU");
                CountDownLatch gate = new CountDownLatch(1);
                mtuGate = gate;
                boolean submitted = false;
                try { submitted = g.requestMtu(REQUESTED_MTU); }
                catch (RuntimeException e) { record(e.toString()); }
                if (submitted) {
                    deadline = () -> {
                        record("回调超时，使用当前分片 " + writePayload + " 字节");
                        mtuGate = null; gate.countDown(); enter("打印就绪");
                    };
                    main.postDelayed(deadline, 1500);
                } else {
                    record("请求未入队，使用当前分片");
                    mtuGate = null; gate.countDown(); enter("打印就绪");
                }
            } else enter("打印就绪");
            ready = true;
            listener.connection(true); message(readyMessage());
        }
        @Override public void onCharacteristicWrite(BluetoothGatt g, BluetoothGattCharacteristic c, int status) {
            if (g != gatt || !c.getUuid().equals(WRITE)) return;
            writeStatus = status;
            CountDownLatch latch = writeLatch; if (latch != null) latch.countDown();
        }
        @Override public void onCharacteristicChanged(BluetoothGatt g, BluetoothGattCharacteristic c, byte[] value) {
            receive(g, c, value);
        }
        @Override public void onCharacteristicChanged(BluetoothGatt g, BluetoothGattCharacteristic c) {
            if (Build.VERSION.SDK_INT < 33) receive(g, c, c.getValue());
        }
    };
    private String readyMessage() {
        return "打印机已就绪 · MTU " + negotiatedMtu + " · 每片 " + writePayload + " 字节";
    }
    /** 先订阅确认通道，订阅成功后再尝试增大分片。 */
    private void subscribe(BluetoothGatt g) {
        if (g != gatt) return;
        BluetoothGattService service = g.getService(SERVICE);
        BluetoothGattCharacteristic rx = service == null ? null : service.getCharacteristic(NOTIFY);
        BluetoothGattDescriptor cccd = rx == null ? null : rx.getDescriptor(CCCD);
        if (cccd == null || !g.setCharacteristicNotification(rx, true)) {
            fail("无法启用本地通知", -1, false); return;
        }
        boolean ok;
        int result = -1;
        if (Build.VERSION.SDK_INT >= 33) {
            result = g.writeDescriptor(cccd, BluetoothGattDescriptor.ENABLE_NOTIFICATION_VALUE);
            ok = result == BluetoothStatusCodes.SUCCESS;
        }
        else { cccd.setValue(BluetoothGattDescriptor.ENABLE_NOTIFICATION_VALUE); ok = g.writeDescriptor(cccd); }
        if (!ok) { fail("订阅请求未入队", result, false); }
    }
    private void receive(BluetoothGatt g, BluetoothGattCharacteristic c, byte[] value) {
        if (g == gatt && c.getUuid().equals(NOTIFY) && value != null)
            ackParser.feed(value, a -> { if (!acks.offer(a)) { acks.poll(); acks.offer(a); } });
    }
    /** 使用实际MTU减3与模块248字节上限中的较小值分片，逐片等待GATT回调。 */
    private void write(byte[] data) throws Exception {
        BluetoothGatt g = gatt; BluetoothGattCharacteristic characteristic = tx;
        if (!ready || g == null || characteristic == null) throw new IOException("蓝牙未连接");
        for (int offset = 0; offset < data.length;) {
            if (!ready || g != gatt) throw new IOException("蓝牙连接中断；当前图块可能已打印");
            int count = Math.min(writePayload, data.length - offset);
            byte[] part = Arrays.copyOfRange(data, offset, offset + count);
            CountDownLatch latch = new CountDownLatch(1); writeStatus = -1; writeLatch = latch;
            boolean ok;
            if (Build.VERSION.SDK_INT >= 33) ok = g.writeCharacteristic(characteristic, part, BluetoothGattCharacteristic.WRITE_TYPE_DEFAULT) == BluetoothStatusCodes.SUCCESS;
            else { characteristic.setWriteType(BluetoothGattCharacteristic.WRITE_TYPE_DEFAULT); characteristic.setValue(part); ok = g.writeCharacteristic(characteristic); }
            if (!ok || !latch.await(5, TimeUnit.SECONDS) || writeStatus != BluetoothGatt.GATT_SUCCESS)
                throw new IOException("蓝牙写入失败；请重新连接，检查纸面后决定是否重印");
            writeLatch = null;
            offset += count;
        }
    }
    private void request(long session, int seq, int op, byte[] payload) throws Exception {
        byte[] frame = PrintProtocol.frame(session, seq, op, payload);
        for (int attempt = 0; attempt < 3; attempt++) {
            write(frame);
            long deadline = System.nanoTime() + TimeUnit.SECONDS.toNanos(9);
            while (System.nanoTime() < deadline) {
                if (!ready) throw new IOException("蓝牙已断开；请检查已打印内容后重新连接");
                PrintProtocol.Ack a = acks.poll(200, TimeUnit.MILLISECONDS);
                if (a == null || a.session != session || a.seq != seq || a.op != op) continue;
                if (a.status != 0) throw new IOException(PrintProtocol.error(a.status, a.detail));
                if (a.maxPayload < PrintProtocol.MAX_PAYLOAD) throw new IOException("固件协议版本不匹配，请更新MCU固件");
                return;
            }
            message("正在等待MCU确认，重试 " + (attempt + 1) + "/2（不会重复打印同一块）");
        }
        throw new IOException("MCU未确认：请确认已烧录配套固件、串口双向连接及921600 8N1；当前块可能已打印");
    }
    public void cancel() { cancel = true; message("正在等待当前小块完成，然后取消…"); }
    public void print(List<byte[]> payloads) { print(payloads, true); }
    public void controlPaper(int rows, boolean reverse) { print(PrintProtocol.paper(rows, reverse), false); }
    private void print(List<byte[]> payloads, boolean finalFeed) {
        if (!ready) { message("请先连接打印机"); return; }
        if (!busy.compareAndSet(false, true)) return;
        cancel = false;
        main.post(() -> listener.progress(0, payloads.size()));
        BluetoothGatt jobGatt = gatt;
        worker.execute(() -> {
            String error = null;
            long session = 0; while (session == 0) session = new SecureRandom().nextInt() & 0xffffffffL;
            int seq = 0; boolean begun = false;
            try {
                CountDownLatch gate = mtuGate;
                if (gate != null) gate.await();
                if (!ready || gatt != jobGatt) throw new IOException("打印机已断开");
                acks.clear(); request(session, seq++, 1, new byte[0]);
                request(session, seq++, 2, new byte[0]); begun = true;
                for (int i = 0; i < payloads.size(); i++) {
                    if (cancel) break;
                    request(session, seq++, 3, payloads.get(i));
                    final int done = i + 1; main.post(() -> { if (!disposed) listener.progress(done, payloads.size()); });
                }
                if (cancel) { request(session, seq++, 5, new byte[0]); error = "已取消，已经打印的部分会保留"; }
                else request(session, seq++, finalFeed ? 4 : 5, new byte[0]); // 纯电机控制不追加打印任务末尾24行
                begun = false;
            } catch (Exception e) {
                error = e.getMessage() == null ? e.toString() : e.getMessage();
                // 任意不确定传输失败都断开；MCU在30秒租约到期后释放，避免把半帧当取消命令。
                BluetoothGatt failed = jobGatt;
                main.post(() -> { if (failed != null && failed == gatt) {
                    if (writeStatus == BluetoothGatt.GATT_INSUFFICIENT_AUTHENTICATION ||
                        writeStatus == BluetoothGatt.GATT_INSUFFICIENT_ENCRYPTION) fail("打印写入需要认证", writeStatus, false);
                    else disconnect();
                } });
                if (begun) error += "。若打印机暂忙，请等待30秒后重试";
            } finally {
                busy.set(false); final String result = error;
                main.post(() -> { if (!disposed) listener.finished(result); });
            }
        });
    }
    public void close() { stopScan(); disconnect(); disposed = true; scanClock.shutdownNow(); worker.shutdownNow(); }
}
