
using System;
using System.IO;
using System.Text;
using System.Collections.Generic;
using System.Security.Cryptography;

class DecodeBatch {
  static string[] Obj = { "Null","Visual","Canvas","Transform","TransformCollection","TimelineAnimation","AnimationCollection","Texture","Font","FontFile","Resource","Timeline","PhysicsModel","PhysicsAnimation" };
  static Dictionary<int,string> Attr = new Dictionary<int,string> {
    {16,"Visual_SetAlpha"},{17,"Visual_SetTexture"},{18,"Visual_SetRect"},{19,"Visual_SetAlphaAnimations"},{20,"Visual_SetTransforms"},{21,"Visual_SetFlags"},{22,"Visual_SetRect4Color"},{23,"Visual_SetVertex"},{24,"Visual_SetVideoPipe"},{25,"Visual_SetAllVertexUV"},{26,"Visual_SetTextureZoomMode"},{27,"Visual_SetMetaImage"},{28,"Visual_SetUVAnimations"},{29,"Visual_SetPositionProvider"},
    {32,"Transform_SetAnimations"},{33,"Transform_SetField"},{64,"FontFile_LoadUrl"},{65,"FontFile_LoadData"},{80,"Texture_LoadUrl"},{81,"Texture_LoadData"},{82,"Texture_Size"},
    {96,"Timeline_SetRate"},{97,"Timeline_SetOffset"},{98,"Timeline_SetValue"},{99,"Timeline_SetValueAnimations"},{100,"Timeline_SetCallback"},{101,"Timeline_ClearCallback"},
    {112,"Canvas_DrawText"},{113,"Canvas_FillRect"},{114,"Canvas_CloseGraphics"},{115,"Canvas_DrawPath"},{116,"Canvas_SetTransform"},{117,"Canvas_HorizontalFade"},{118,"Canvas_NewTexture"},{119,"Canvas_DrawTextExt"},{120,"Canvas_DrawTextHighlight"},{121,"Canvas_DrawTextExtHighlight"},{122,"Canvas_DrawTextEffect"},
    {128,"Physics_PanelSize"},{129,"Physics_WindowSize"},{130,"Physics_PushSize"},{131,"Physics_Sensitivity"},{132,"Physics_Selection"},{133,"Physics_MaximumVelocity"},{134,"Physics_Visible"},{135,"Physics_Focus"},{136,"Physics_FocusSource"} };
  static uint U(byte[] b, int o) { return BitConverter.ToUInt32(b, o); }
  static int I(byte[] b, int o) { return BitConverter.ToInt32(b, o); }
  static float F(byte[] b, int o) { return BitConverter.ToSingle(b, o); }
  static string Str(byte[] b, ref int o) {
    int len = 0, sh = 0;
    while (true) { byte x = b[o++]; len |= (x & 0x7f) << sh; if ((x & 0x80) == 0) break; sh += 7; }
    string s = Encoding.UTF8.GetString(b, o, len); o += len; return s;
  }
  static string Hex(byte[] b, int o, int n) { var sb = new StringBuilder(); for (int i = 0; i < n && o + i < b.Length; i++) sb.Append(b[o+i].ToString("x2")); return sb.ToString(); }
  static Dictionary<uint, MemoryStream> tex = new Dictionary<uint, MemoryStream>();
  static string outDir;
  static void SaveTex(uint id) {
    if (!tex.ContainsKey(id)) return;
    byte[] d = tex[id].ToArray();
    string ext = (d.Length > 3 && d[0] == 0x89 && d[1] == 0x50) ? ".png" : (d.Length > 2 && d[0] == 0xff && d[1] == 0xd8) ? ".jpg" : ".bin";
    string fn = Path.Combine(outDir, "tex" + id + ext);
    File.WriteAllBytes(fn, d);
    string h; using (var s = SHA1.Create()) h = BitConverter.ToString(s.ComputeHash(d)).Replace("-", "").ToLower();
    Console.WriteLine("      => texture {0} complete? {1} bytes sha1={2} saved {3}", id, d.Length, h, Path.GetFileName(fn));
  }
  static void Main(string[] args) {
    outDir = args[0];
    Directory.CreateDirectory(outDir);
    for (int fi = 1; fi < args.Length; fi++) {
      byte[] b = File.ReadAllBytes(args[fi]);
      Console.WriteLine("===== " + Path.GetFileName(args[fi]) + " len=" + b.Length);
      int o = 0;
      while (o + 4 <= b.Length) {
        uint h = U(b, o); int op = (int)(h & 0xff); int sub = (int)(h >> 8);
        int start = o;
        try {
          if (op == 1) {
            uint id = U(b,o+4), ps = U(b,o+8);
            string extra = "";
            if (sub == 8) extra = string.Format("fontfile={0} size={1}", U(b,o+12), F(b,o+16));
            else if (ps > 0) extra = "payload " + Hex(b, o+12, (int)ps);
            Console.WriteLine("{0:x5} CREATE {1} id={2} psize={3} {4}", start, sub < Obj.Length ? Obj[sub] : "?"+sub, id, ps, extra);
            o += 12 + (int)ps; continue;
          }
          if (op == 2 || op == 11 || op == 5) { Console.WriteLine("{0:x5} OP{1} id={2}", start, op, U(b,o+4)); o += 8; continue; }
          if (op == 3) { Console.WriteLine("{0:x5} OP3(addchild?) parent={1} child={2} z={3}", start, U(b,o+4), U(b,o+8), U(b,o+12)); o += 16; continue; }
          if (op == 4) { Console.WriteLine("{0:x5} OP4 parent={1} child={2}", start, U(b,o+4), U(b,o+8)); o += 12; continue; }
          if (op == 7) {
            uint id = U(b,o+4); int size = (int)U(b,o+8); int p = o + 12;
            string name = Attr.ContainsKey(sub) ? Attr[sub] : "attr"+sub;
            string extra = "";
            int q = p;
            switch (sub) {
              case 18: extra = string.Format("rect x={0} y={1} w={2} h={3} color={4:x8}", I(b,p), I(b,p+4), I(b,p+8), I(b,p+12), U(b,p+16)); break;
              case 17: extra = "texture=" + U(b,p); break;
              case 16: extra = "alpha=" + F(b,p); break;
              case 21: extra = "flags=" + U(b,p).ToString("x"); break;
              case 64: case 80: extra = "url=" + Str(b, ref q); break;
              case 81: {
                int n = size - 24; int ds = p + 24;
                bool first = I(b,p+8) != 0 || I(b,p+12) != 0;
                if (first || !tex.ContainsKey(id)) { if (tex.ContainsKey(id)) SaveTex(id); tex[id] = new MemoryStream(); }
                tex[id].Write(b, ds, n);
                extra = string.Format("hdr [{0} {1} {2} {3} {4} {5}] chunk={6}{7}", I(b,p), I(b,p+4), I(b,p+8), I(b,p+12), I(b,p+16), I(b,p+20), n, first ? " FIRST" : "");
                break; }
              case 112: case 119: case 120: case 122: {
                extra = string.Format("font={0} x={1} y={2}", U(b,p), F(b,p+4), F(b,p+8));
                q = p + (sub == 112 ? 24 : 28);
                extra += " text='" + Str(b, ref q) + "'";
                break; }
              case 113: extra = string.Format("fill {0}", Hex(b,p,size)); break;
              default: extra = "data " + Hex(b,p,Math.Min(size,40)); break;
            }
            Console.WriteLine("{0:x5} SET {1} id={2} size={3} {4}", start, name, id, size, extra);
            o = p + size;
            continue;
          }
          Console.WriteLine("{0:x5} UNKNOWN op={1} sub={2} raw={3}", start, op, sub, Hex(b,o,16));
          break;
        } catch (Exception ex) { Console.WriteLine("ERR at {0:x} {1}", start, ex.Message); break; }
      }
      Console.WriteLine("end offset {0} of {1}", o, b.Length);
    }
    foreach (uint k in new List<uint>(tex.Keys)) SaveTex(k);
  }
}

