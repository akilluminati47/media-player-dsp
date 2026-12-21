"""Makes MediaPlayer.ico: Media Player's own app icon, unchanged, from the
hand-drawn size it ships for each icon size (the taskbar's unplated ones).

python make-icon.py (Get-AppxPackage Microsoft.ZuneMusic).InstallLocation
"""
import os, sys
from PIL import Image

if len(sys.argv) < 2:
    sys.exit('usage: make-icon.py <Media Player install folder>  '
             '((Get-AppxPackage Microsoft.ZuneMusic).InstallLocation)')
assets = os.path.join(sys.argv[1], 'Assets')
here = os.path.dirname(os.path.abspath(__file__))


def art(size):
    p = os.path.join(assets, 'MediaPlayerAppList.targetsize-%d_altform-unplated.png' % size)
    if os.path.exists(p):
        return Image.open(p).convert('RGBA')
    return None


sizes = [16, 20, 24, 32, 40, 48, 64, 96, 128, 256]
big = art(256)
frames = []
for s in sizes:
    im = art(s) or big.resize((s, s), Image.LANCZOS)  # 128 isn't shipped
    frames.append(im if im.size == (s, s) else im.resize((s, s), Image.LANCZOS))
out = os.path.join(here, 'MediaPlayer.ico')
frames[-1].save(out, format='ICO', sizes=[(s, s) for s in sizes], append_images=frames[:-1])
print(out)
