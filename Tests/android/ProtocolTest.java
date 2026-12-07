package cn.cms.printer;

import java.io.*;
import java.nio.file.*;
import java.nio.charset.CharacterCodingException;
import java.util.*;

/** 在主机上直接运行App的生产编码器，并输出给真实MCU解析器的互操作夹具。 */
public final class ProtocolTest {
    private static void check(boolean ok) { if (!ok) throw new AssertionError(); }
    private static byte[] ack(long session, int seq) {
        byte[] a = new byte[16]; a[0] = 0x1e; a[1] = 0x62; a[2] = 1; a[3] = (byte)0x83;
        for (int i = 0; i < 4; i++) a[4 + i] = (byte)(session >>> (8 * i));
        PrintProtocol.put16(a, 8, seq); PrintProtocol.put16(a, 12, 416); PrintProtocol.put16(a, 14, PrintProtocol.crc(a, 2, 12)); return a;
    }
    private static void fixture(String path, List<byte[]> rows) throws IOException {
        long session = 0x763412L; int seq = 0;
        try (OutputStream out = Files.newOutputStream(Paths.get(path))) {
            out.write(PrintProtocol.frame(session, seq++, 1, new byte[0]));
            out.write(PrintProtocol.frame(session, seq++, 2, new byte[0]));
            for (byte[] row : rows) { check(row.length <= 416); out.write(PrintProtocol.frame(session, seq++, 3, row)); }
            out.write(PrintProtocol.frame(session, seq, 4, new byte[0]));
        }
    }
    public static void main(String[] args) throws Exception {
        check(PrintProtocol.crc("123456789".getBytes("US-ASCII"), 0, 9) == 0x29b1);
        check(Arrays.equals(Receipt.gbk("你好ABC"), new byte[]{(byte)0xc4,(byte)0xe3,(byte)0xba,(byte)0xc3,65,66,67}));
        for (String invalid : new String[]{"😀", "\t", "\u0000", "\u0080"}) {
            boolean rejected = false; try { Receipt.gbk(invalid); } catch (CharacterCodingException e) { rejected = true; } check(rejected);
        }
        String thirtyOne = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
        List<String> wrapped = Receipt.wrap(thirtyOne + "你B", 1);
        check(wrapped.size() == 2 && wrapped.get(0).equals(thirtyOne) && wrapped.get(1).equals("你B"));
        check(Receipt.wrap("你好你好你好你好你", 2).size() == 2);
        byte[] a = ack(0x87654321L, 512); int[] count = {0};
        for (int split = 0; split <= a.length; split++) {
            PrintProtocol.AckParser parser = new PrintProtocol.AckParser(); count[0] = 0;
            PrintProtocol.AckSink sink = v -> { check(v.session == 0x87654321L && v.seq == 512 && v.op == 3 && v.maxPayload == 416); count[0]++; };
            parser.feed(Arrays.copyOfRange(a, 0, split), sink); parser.feed(Arrays.copyOfRange(a, split, a.length), sink); check(count[0] == 1);
        }
        PrintProtocol.AckParser parser = new PrintProtocol.AckParser(); count[0] = 0;
        byte[] bad = a.clone(); bad[14] ^= 1;
        parser.feed(new byte[]{1,2,0x1e,0x1e,3}, v -> count[0]++); parser.feed(bad, v -> count[0]++);
        parser.feed(a, v -> count[0]++); parser.feed(a, v -> count[0]++); check(count[0] == 2);
        byte[] image = new byte[216 * 48]; Arrays.fill(image, (byte)0xa5);
        List<byte[]> imageRows = PrintProtocol.image(image); check(imageRows.size() == 28 && imageRows.get(1).length == 406);
        byte[] partial = new byte[9 * 48]; check(PrintProtocol.image(partial).get(2).length == 70);
        fixture(args[0] + "/app-image.wire", imageRows);
        fixture(args[0] + "/app-text.wire", PrintProtocol.text(Receipt.sample()));
        System.out.println("Android protocol tests passed: GBK, rejected characters, wrapping, ACK splits/noise/CRC, raster bounds and cross-language fixtures");
    }
}
