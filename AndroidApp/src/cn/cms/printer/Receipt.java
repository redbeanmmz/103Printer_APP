package cn.cms.printer;

import org.json.*;
import java.util.*;
import java.nio.*;
import java.nio.charset.*;

/** 一个段落使用同一组ESC/POS样式；换行和自动折行在发送前确定。 */
public final class Receipt {
    public static final class Block {
        public String text;
        public int align, width = 1, height = 1;
        public boolean bold;
        public Block(String t) { text = t; }
        public JSONObject json() throws JSONException {
            return new JSONObject().put("text", text).put("align", align).put("width", width)
                .put("height", height).put("bold", bold);
        }
    }
    public String name = "我的小票";
    public final List<Block> blocks = new ArrayList<>();
    public String json() throws JSONException {
        JSONArray a = new JSONArray();
        for (Block b : blocks) a.put(b.json());
        return new JSONObject().put("version", 1).put("name", name).put("blocks", a).toString();
    }
    public static Receipt parse(String json) throws JSONException {
        JSONObject o = new JSONObject(json);
        Receipt r = new Receipt(); r.name = o.optString("name", "我的小票");
        JSONArray a = o.getJSONArray("blocks");
        if (a.length() > 200) throw new JSONException("模板超过200个段落");
        for (int i = 0; i < a.length(); i++) {
            JSONObject v = a.getJSONObject(i); Block b = new Block(v.getString("text"));
            b.align = Math.max(0, Math.min(2, v.optInt("align", 0)));
            b.width = v.optInt("width", 1) == 2 ? 2 : 1;
            b.height = v.optInt("height", 1) == 2 ? 2 : 1;
            b.bold = v.optBoolean("bold", false); r.blocks.add(b);
        }
        return r;
    }
    public static Receipt sample() {
        Receipt r = new Receipt(); r.name = "工坊收银小票";
        Block title = new Block("小票工坊"); title.align = 1; title.bold = true; title.width = 2; title.height = 2;
        r.blocks.add(title);
        Block sub = new Block("每一笔，都值得认真记录"); sub.align = 1; r.blocks.add(sub);
        r.blocks.add(new Block("--------------------------------"));
        r.blocks.add(new Block("单号：20261112-001\n桌号：08        人数：2\n时间：2026-11-12 12:30"));
        r.blocks.add(new Block("--------------------------------"));
        r.blocks.add(new Block("商品             数量     金额\n拿铁咖啡          2      36.00\n黄油可颂          1      16.00"));
        r.blocks.add(new Block("--------------------------------"));
        Block total = new Block("合计：52.00 元"); total.bold = true; total.align = 2; total.height = 2; r.blocks.add(total);
        Block tail = new Block("谢谢惠顾，欢迎下次光临！"); tail.align = 1; r.blocks.add(tail);
        return r;
    }
    /** 独立的CMS方案展示模板，保留sample()旧收银模板及用户已存内容。 */
    public static Receipt cmsDemo() {
        Receipt r = new Receipt(); r.name = "CMS32F103 方案展示小票";
        Block title = new Block("CMS打印机工坊"); title.align = 1; title.bold = true; title.width = 2; title.height = 2; r.blocks.add(title);
        Block sub = new Block("CMS32F103 蓝牙打印方案"); sub.align = 1; r.blocks.add(sub);
        r.blocks.add(new Block("--------------------------------"));
        r.blocks.add(new Block("主控芯片：CMS32F103\n蓝牙芯片：CMS32W41x\n通信方式：BLE 双向透传\n串口参数：921600 / 8N1\n串口引脚：PA9 TX / PA10 RX\n打印点宽：384点 / 每行48字节"));
        r.blocks.add(new Block("--------------------------------"));
        Block features = new Block("方案功能展示"); features.bold = true; features.align = 1; r.blocks.add(features);
        r.blocks.add(new Block("GBK中英文外部字库打印\n加粗、对齐、双宽及双高\n图片灰度与黑白点阵打印\nBLE分块传输与MCU确认\nApp票据编辑与本地模板保存\n走纸 / 退纸控制"));
        r.blocks.add(new Block("--------------------------------"));
        Block footer = new Block("CMS蓝牙打印参考方案\n技术演示小票，非交易凭证"); footer.align = 1; r.blocks.add(footer);
        return r;
    }
    /** 严格GBK编码，拒绝emoji等字库无法表示的字符，避免悄悄变成问号。 */
    public static byte[] gbk(String s) throws CharacterCodingException {
        ByteBuffer b = Charset.forName("GBK").newEncoder().onMalformedInput(CodingErrorAction.REPORT)
            .onUnmappableCharacter(CodingErrorAction.REPORT).encode(CharBuffer.wrap(s));
        byte[] a = new byte[b.remaining()]; b.get(a);
        for (int i = 0; i < a.length; i++) {
            int c = a[i] & 255;
            if (c >= 0x20 && c <= 0x7e) continue;
            if (c >= 0x81 && c <= 0xfe && i + 1 < a.length) {
                int lo = a[++i] & 255;
                if (lo >= 0x40 && lo <= 0xfe && lo != 0x7f) continue;
            }
            throw new CharacterCodingException();
        }
        return a;
    }
    /** 每个GBK字节对应12个基础点宽，且只在完整字符边界折行。 */
    public static List<String> wrap(String text, int scale) throws CharacterCodingException {
        List<String> out = new ArrayList<>();
        for (String raw : text.replace("\r\n", "\n").replace('\r', '\n').split("\n", -1)) {
            StringBuilder line = new StringBuilder(); int bytes = 0;
            for (int i = 0; i < raw.length();) {
                int cp = raw.codePointAt(i); String s = new String(Character.toChars(cp));
                int n = gbk(s).length;
                if (bytes + n > 32 / scale) { out.add(line.toString()); line.setLength(0); bytes = 0; }
                line.append(s); bytes += n; i += Character.charCount(cp);
            }
            out.add(line.toString());
        }
        return out;
    }
}
