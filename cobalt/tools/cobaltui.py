"""Makes GenerateXRD's decompile of the Palm build's screens into Cobalt's:

- a window constraints resource (frmb) for every form, with the form's ID, as
  building-cobalt-apps.md section 5 asks. A main form starts at 160 x 160 and
  follows the input area up to the full height (160 x 226 on the T|X); a modal
  form keeps its own size. 0x4 is winFlagBackBuffer, which lets the shared
  code draw outside update events, as it does on Palm OS 5;
- the About text in the Cobalt programs' form: "<Name> <version>, a <what it
  is> for Palm OS Cobalt on the T|X."

    python3 -I cobaltui.py IN.xrd OUT.xrd
"""
import re
import sys

ABOUT_PALM = " for Palm OS 5, build ^1."
ABOUT_COBALT = ", a fuel log for Palm OS Cobalt on the T|X. Build ^1."

FRMB = """	<WINDOW_CONSTRAINTS_RESOURCE RESOURCE_ID="{id}">
		<VERSION> 1 </VERSION>
		<WINDOW_CREATE_FLAGS> 0x00000004 </WINDOW_CREATE_FLAGS>
		<WINDOW_X_POS> {x} </WINDOW_X_POS>
		<WINDOW_Y_POS> {y} </WINDOW_Y_POS>
		<WINDOW_WIDTH_MIN> {w} </WINDOW_WIDTH_MIN>
		<WINDOW_WIDTH_MAX> {w} </WINDOW_WIDTH_MAX>
		<WINDOW_WIDTH_PREF> {w} </WINDOW_WIDTH_PREF>
		<WINDOW_HEIGHT_MIN> {h} </WINDOW_HEIGHT_MIN>
		<WINDOW_HEIGHT_MAX> {hmax} </WINDOW_HEIGHT_MAX>
		<WINDOW_HEIGHT_PREF> {hmax} </WINDOW_HEIGHT_PREF>
	</WINDOW_CONSTRAINTS_RESOURCE>
"""


def number(block, tag):
    m = re.search(r"<%s>\s*(\d+)\s*</%s>" % (tag, tag), block)
    if not m:
        raise SystemExit("no %s in a form" % tag)
    return int(m.group(1))


def main(src, dst):
    text = open(src, encoding="utf-8").read()
    if text.count(ABOUT_PALM) != 1:
        raise SystemExit("the About text is not where it was: %d matches" % text.count(ABOUT_PALM))
    text = text.replace(ABOUT_PALM, ABOUT_COBALT)
    frmbs = []
    for m in re.finditer(r'<FORM_RESOURCE RESOURCE_ID="(\d+)".*?</FORM_RESOURCE>', text, re.S):
        form = m.group(0)
        bounds = re.search(r"<BOUNDS>(.*?)</BOUNDS>", form, re.S).group(1)
        x, y, w, h = (number(bounds, t) for t in ("LEFT", "TOP", "WIDTH", "HEIGHT"))
        modal = re.search(r"<MODAL>\s*TRUE\s*</MODAL>", form) is not None
        frmbs.append(FRMB.format(id=m.group(1), x=x, y=y, w=w, h=h, hmax=h if modal else 32767))
    if not frmbs:
        raise SystemExit("no forms")
    end = text.rindex("</PALMOS_RESOURCE_FILE>")
    text = text[:end] + "".join(frmbs) + "\n" + text[end:]
    open(dst, "w", encoding="utf-8").write(text)
    print("cobaltui: %d forms, %d frmb" % (len(frmbs), len(frmbs)))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
