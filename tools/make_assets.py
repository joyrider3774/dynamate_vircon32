#!/usr/bin/env python3
"""Builds the Vircon32 textures of Dynamate from the Playdate version's colour graphics and fonts.

The Playdate version's screens are 320x240: every picture is scaled 1.5 times (to 360 high) with a
smooth filter and the 480 pixel wide screen gets an 80 pixel bar on either side, like the Puzzle Land
port has. The 15 pixel pieces become 23 pixel ones, drawn every 22.5 pixels (a pixel of overlap every
other one).

The menu fonts (SFont pictures: the glyphs side by side, marks on the top row between them) become
fonts for the TextFonts library. The level information's font (Roboto Black) is made from
assets/fonts/Roboto-Black.ttf with the ttftovircon32 tool instead: ttftovircon Roboto-Black.ttf 17

Writes assets/graphics/textureN.png (at most 1024x1024 each), src/images.h, and the fonts for the
TextFonts library: src/fonts/FontDark and FontLight (.png and .h).

usage: python tools/make_assets.py
"""
import os
from PIL import Image, ImageDraw, ImageEnhance

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "assets", ".original", "graphics")
OUT = os.path.join(ROOT, "assets", "graphics")
HEADER = os.path.join(ROOT, "src", "images.h")
SCALE = 1.5
TEX = 1024
TILE = 15
TILE_OUT = 23


def load(name):
    return Image.open(os.path.join(SRC, name + ".png")).convert("RGBA")


def scale(im, w=None, h=None):
    if w is None:
        w, h = round(im.width * SCALE), round(im.height * SCALE)
    return im.resize((max(1, w), max(1, h)), Image.LANCZOS)


def sfont(name):
    """the glyphs of an SFont picture, as SFont_Write draws them: (char, picture, offset, advance)"""
    im = load(name)
    px = im.load()
    marks = []
    x = 0
    while x < im.width:
        if px[x, 0][3] > 0:
            marks.append(x)
            while x < im.width and px[x, 0][3] > 0:
                x += 1
            marks.append(x)
        x += 1
    maxpos = x - 1
    glyphs = []
    space = marks[2] - marks[1]
    for ch in range(33, 127):
        o = (ch - 33) * 2 + 1
        if o + 2 >= len(marks) or o > maxpos:
            break
        sx = (marks[o] + marks[o - 1]) // 2
        w = (marks[o + 2] + marks[o + 1]) // 2 - sx
        off = -(marks[o] - marks[o - 1]) / 2.0
        adv = marks[o + 1] - marks[o]
        g = im.crop((sx, 1, sx + w, im.height))
        glyphs.append((ch, g, off, adv))
    return glyphs, space, im.height - 1


def sidebar(background):
    """an 80x360 bar out of the play field's colour, with a frame and the five colours of stones"""
    bg = scale(background)
    bar = bg.crop((10, 0, 90, 360)).convert("RGBA")
    bar = ImageEnhance.Brightness(bar).enhance(0.8)
    d = ImageDraw.Draw(bar)
    d.rectangle((0, 0, 79, 359), outline=(90, 75, 45, 255), width=3)
    d.rectangle((3, 3, 76, 356), outline=(225, 210, 170, 255), width=1)
    pieces = load("pieces")
    # the solid stones: black, yellow, red, green, blue (pieces 12 to 16)
    for i, n in enumerate([14, 15, 16, 13, 12]):
        t = pieces.crop((0, n * TILE, TILE, (n + 1) * TILE))
        t = t.resize((45, 45), Image.LANCZOS)
        bar.alpha_composite(t, (17, 22 + i * 68))
    return bar


def main():
    images = []  # (name, picture)

    def add(name, im):
        images.append((name, im))

    for n in ["background", "titlescreen", "intro1", "intro2", "intro3", "intro4", "leveltitle",
              "locked", "unlocked", "pieceoutsideplayfield", "infiniteloop", "deathpiece", "outofmoves",
              "levelcompleted"]:
        add(n, scale(load(n)))
    # only its first two lines: the rest asks to play the levels made with the level editor, which this
    # version does not have
    add("alllevelscompleted", scale(load("alllevelscompleted").crop((0, 0, 134, 27))))
    # the menu panel, its inside see through as the Playdate version makes it (alpha 0.75)
    menu = load("menu")
    px = menu.load()
    for y in range(3, 3 + menu.height - 7):
        for x in range(3, 3 + menu.width - 8):
            r, g, b, a = px[x, y]
            px[x, y] = (r, g, b, int(a * 0.75))
    add("menu", scale(menu))
    # the cursor's 4 frames and the 35 pieces
    cursor = load("cursor")
    for i in range(4):
        add("cursor%d" % i, scale(cursor.crop((i * TILE, 0, i * TILE + TILE, TILE)), TILE_OUT, TILE_OUT))
    pieces = load("pieces")
    for i in range(pieces.height // TILE):
        add("piece%d" % i, scale(pieces.crop((0, i * TILE, TILE, (i + 1) * TILE)), TILE_OUT, TILE_OUT))
    left = sidebar(load("background"))
    add("sidebarleft", left)
    add("sidebarright", left.transpose(Image.FLIP_LEFT_RIGHT))

    fonts = [("Dark", sfont("darkfont14pt")), ("Light", sfont("lightfont14pt"))]

    # shelf packing, tallest first, a pixel of space around each picture
    order = sorted(range(len(images)), key=lambda i: (-images[i][1].height, -images[i][1].width))
    textures = []
    placed = {}
    for i in order:
        name, im = images[i]
        w, h = im.width + 1, im.height + 1
        done = False
        for t, tex in enumerate(textures):
            for shelf in tex["shelves"]:
                if h <= shelf["h"] and shelf["x"] + w <= TEX:
                    placed[name] = (t, shelf["x"], shelf["y"])
                    shelf["x"] += w
                    done = True
                    break
            if done:
                break
            if tex["y"] + h <= TEX:
                tex["shelves"].append({"y": tex["y"], "h": h, "x": w})
                placed[name] = (t, 0, tex["y"])
                tex["y"] += h
                done = True
                break
        if not done:
            textures.append({"shelves": [{"y": 0, "h": h, "x": w}], "y": h})
            placed[name] = (len(textures) - 1, 0, 0)

    os.makedirs(OUT, exist_ok=True)
    sheets = [Image.new("RGBA", (max(s["x"] for s in t["shelves"]), t["y"]), (0, 0, 0, 0)) for t in textures]
    for name, im in images:
        t, x, y = placed[name]
        sheets[t].paste(im, (x, y))
    for f in os.listdir(OUT):
        if f.startswith("texture") and f.endswith(".png"):
            os.remove(os.path.join(OUT, f))
    for t, s in enumerate(sheets):
        s.save(os.path.join(OUT, "texture%d.png" % t))

    lines = ["// made by tools/make_assets.py from the Playdate version's colour graphics and fonts, scaled 1.5",
             "// times: do not edit",
             "#ifndef IMAGES_H", "#define IMAGES_H", "",
             "#define TEXTURE_COUNT %d" % len(sheets), "#define IMAGE_COUNT %d" % len(images), ""]
    for i, (name, im) in enumerate(images):
        lines.append("#define IMG_%s %d" % (name.upper(), i))
    lines.append("")
    lines.append("//texture, left, top, width and height of every picture, in the order of the IMG_ numbers")
    lines.append("int[IMAGE_COUNT][5] imageRects = {")
    rows = []
    for name, im in images:
        t, x, y = placed[name]
        rows.append("\t{%d, %d, %d, %d, %d}" % (t, x, y, im.width, im.height))
    lines.append(",\n".join(rows))
    lines.append("};")
    lines.append("")
    lines.append("#endif")
    with open(HEADER, "w", newline="\r\n") as f:
        f.write("\n".join(lines) + "\n")
    for t, s in enumerate(sheets):
        print("texture%d.png %dx%d" % (t, s.width, s.height))
    print("%d pictures" % len(images))
    for i, (fname, font) in enumerate(fonts):
        write_font(fname, font, len(sheets) + i)


def write_font(fname, font, texture_id):
    """A font for the TextFonts library (src/libs/TextFonts/textfont.h), as the Puzzle Land port has them:
    src/fonts/FontX.png with every character in a cell of a 16 by 16 grid, and src/fonts/FontX.h which
    makes a region of each (character number = region number), its hotspot moved for the SFont glyphs
    drawn left of the pen, and sets how far the pen moves after each"""
    glyphs, space, height = font
    scaled = {}
    for ch, g, off, adv in glyphs:
        scaled[ch] = (scale(g), round(off * SCALE), round(adv * SCALE))
    cw = max(g.width for g, o, a in scaled.values()) + 1
    ch_h = round(height * SCALE)
    img = Image.new("RGBA", (16 * cw, 16 * (ch_h + 1)), (0, 0, 0, 0))
    name = "Font" + fname
    out = ["// made by tools/make_assets.py: do not edit",
           "#ifndef %s_H" % name.upper(), "#define %s_H" % name.upper(), "",
           '#include "video.h"', '#include "../libs/TextFonts/textfont.h"', "",
           "#define %s_texture_id %d" % (name, texture_id), "#define %s_region_id 0" % name, "",
           "textfont %s;" % name, "", "void setup%s()" % name, "{",
           "\tselect_texture(%s_texture_id);" % name]
    widths = []
    for c in range(256):
        x = (c % 16) * cw
        y = (c // 16) * (ch_h + 1)
        out.append("\tselect_region(%s_region_id + %d);" % (name, c))
        if c in scaled:
            g, off, adv = scaled[c]
            img.paste(g, (x, y))
            out.append("\tdefine_region(%d, %d, %d, %d, %d, %d);" % (x, y, x + g.width - 1, y + ch_h - 1, x - off, y))
            widths.append(adv)
        else:
            out.append("\tdefine_region(%d, %d, %d, %d, %d, %d);" % (x, y, x, y, x, y))
            widths.append(round(space * SCALE) if c == 32 else 0)
    out += ["\t%s.texture_id = %s_texture_id;" % (name, name),
            "\t%s.character_zero_region_id = %s_region_id;" % (name, name),
            "\t%s.character_height = %d;" % (name, ch_h),
            "\t%s.character_width = %d;" % (name, cw),
            "\t%s.use_variable_width = true;" % name,
            "\t%s.character_separation = 0;" % name,
            "\t%s.line_separation = 0;" % name]
    for c in range(256):
        out.append("\t%s.variable_character_widths[%d] = %d;" % (name, c, widths[c]))
    out += ["}", "", "#endif"]
    fonts_dir = os.path.join(ROOT, "src", "fonts")
    os.makedirs(fonts_dir, exist_ok=True)
    img.save(os.path.join(fonts_dir, name + ".png"))
    with open(os.path.join(fonts_dir, name + ".h"), "w", newline="\r\n") as f:
        f.write("\n".join(out) + "\n")
    print("%s.png %dx%d, texture %d" % (name, img.width, img.height, texture_id))


if __name__ == "__main__":
    main()
