"""Build the 9288S title panorama directly on its native two-bit pixel grid."""
from pathlib import Path
from random import Random
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
WIDTH, HEIGHT = 160, 116
K, D, L, W = range(4)
sky = Image.new("L", (WIDTH, HEIGHT), K)
pen = ImageDraw.Draw(sky)
rng = Random(24)


def dot(x, y, ink):
    pen.point((x, y), ink)


def box(x, y, w, h, ink):
    pen.rectangle((x, y, x+w-1, y+h-1), ink)


def line(ink, *points):
    pen.line(points, ink)


def shape(ink, *points):
    pen.polygon(points, ink)


def stamp(x, y, rows, ink=K):
    for v, row in enumerate(rows):
        for u, mark in enumerate(row):
            if mark != '.':
                dot(x+u, y+v, ink if mark == '#' else int(mark))


def night():
    # Keep a dark pocket behind the lettering, with mist rising at the right.
    shape(D, 0,56, 9,61, 24,61, 43,66, 66,60, 80,60, 90,47, 106,29,
          132,24, 159,16, 159,100, 0,100)
    for x in range(WIDTH):
        for y in range(60):
            if not sky.getpixel((x,y)) and sky.getpixel((x,y+1)) and (x<5 or x>86):
                for j in range(2,9):
                    if j<8 and (x+y+j)%2==0 or (j>=8 and x%2==0 and (x+y+j)%4==0):
                        dot(x,y-j,D)
                break
    for _ in range(94):
        x,y=rng.randrange(160),rng.randrange(65)
        if not (4<x<85 and 0<=y<60):
            dot(x,y,rng.choice([D,L,W]))
    for x,y in [(4,31),(90,8),(89,24),(152,8)]:
        line(L,x-1,y,x+1,y)
        line(L,x,y-2,x,y+2)
        dot(x,y,W)

    # A full moon behind the tallest spire.
    cx,cy=120,33
    for y in range(cy-29,cy+30):
        for x in range(cx-29,cx+30):
            r=(x-cx)**2+(y-cy)**2
            if r<=23**2+8:
                dot(x,y,W if r<22**2+21 else L)
            elif r<=28**2 and (x+y)%2==0:
                dot(x,y,L if r<25**2 else D)
    for x,y,w,c in [(135,26,24,L),(141,24,18,D),(129,29,20,L),
                    (89,34,21,L),(84,36,19,D),(95,38,9,L),
                    (138,39,22,K),(131,41,29,D),(144,43,10,K),
                    (85,45,20,K),(7,60,29,L),(1,62,16,L)]:
        box(x,y,w,1,c)
    shape(L, 88,34,99,31,105,33,108,34)
    shape(D, 133,26,145,23,150,24,159,22,159,26)
    shape(K, 135,39,146,36,151,37,159,34,159,39)
    # Two bats crossing the light.
    stamp(99,24,['##.....##','..##.##..','...###...','....#....'])
    stamp(107,19,['#...#','.###.','..#..'])


def ridges():
    shape(L, 0,66, 6,63, 21,69, 27,65, 39,72, 48,67, 59,71, 73,63, 77,64,
          82,61, 85,61, 97,48, 116,61, 133,55, 154,46, 159,47, 159,109, 0,109)
    shape(W, 0,79, 14,76, 27,75, 38,78, 58,73, 64,75, 72,72, 90,73,
          114,77, 150,68, 159,69, 159,108, 0,108)
    for y in (68,70,73,75,77,79,82,87):
        for _ in range(4):
            x=rng.randrange(160)
            box(x,y,rng.randint(4,18),1,W if sky.getpixel((x,y))==L else L)
    shape(D, 0,60, 9,65, 20,78, 31,83, 40,78, 43,74, 48,73, 52,68,
          55,71, 59,69, 70,80, 74,82, 84,78, 105,80, 149,64, 159,55,
          159,105, 0,105)
    shape(L, 52,69, 55,73, 59,70, 68,82, 61,77, 63,81, 56,76, 57,79)
    shape(L, 0,86, 31,79, 47,88, 65,83, 82,85, 114,79, 159,76, 159,110, 0,110)
    # A bright band of fog separates the foreground traveller from the hills.
    shape(L, 17,77, 28,77, 30,75, 37,74, 47,79, 39,82, 16,90)
    shape(W, 16,80, 27,79, 37,80, 46,83, 32,84, 20,90)
    line(W,18,76,26,76)
    line(L,15,70,31,70)
    line(L,66,66,82,66)
    for y in range(87,100):
        for _ in range(3):
            box(rng.randrange(42,110),y,rng.randint(4,18),1,rng.choice([W,D,L]))


def spire(x, y, r, rise, base, banner=False):
    # A stepped slate roof over a narrow stone drum.
    tip=y-rise
    if banner:
        line(K,x,tip-6,x,tip)
        stamp(x+1,tip-6,['####....##','#########.','######....','...##.....'],K)
    for j in range(rise+1):
        radius=(r+1)*j*j//(rise*rise)
        box(x-radius,tip+j,2*radius+1,1,K)
        if radius>=2:
            dot(x-radius+1,tip+j,D)
    box(x-r,y+1,2*r+1,base-y,K)
    box(x-r+1,y+3,max(1,r//2),base-y-2,D)
    box(x-r-1,y,2*r+3,2,K)
    box(x-r,y,2*r+1,1,D)
    for j in range(y+4,base-2,8):
        box(x,j,1,3,W)
        if r>4:
            box(x+3,j,1,3,L)
            box(x-r+1,j,1,3,W)
        if r>=4:
            box(x-r+1,j+5,2*r-1,1,D)


def fortress():
    spire(145,59,3,15,79)
    spire(87,64,3,10,79)
    spire(110,43,4,17,72)
    spire(134,44,4,16,74)
    spire(121,36,6,18,70,True)
    box(101,55,34,23,K)
    for x in range(101,135,4):
        box(x,52,2,4,K)
    box(101,57,34,1,D)
    spire(100,54,5,19,80,False)
    spire(138,59,4,18,78)
    spire(127,57,3,14,77)
    # High hall and lancet windows.
    shape(K,103,63,115,44,125,63)
    line(D,103,63,115,44,124,61)
    box(107,61,16,14,K)
    for x in (111,115,119):
        y=52 if x==115 else 56
        box(x,y,1,62-y,L)
        box(x,y,1,4,W)
    box(82,72,70,10,K)
    for x in range(82,153,4):
        box(x,69,2,4,K)
    box(82,73,69,1,D)
    box(131,74,2,8,D)
    box(143,74,2,8,D)
    for x in range(85,152,5):
        box(x,76,1,2,L)
    # Gatehouse and the illuminated entrance above the bridge.
    box(89,66,21,15,K)
    for x in range(89,110,4):
        box(x,63,2,4,K)
    box(90,67,19,1,L)
    box(91,69,2,12,D)
    box(106,69,2,12,D)
    for u in range(-3,4):
        y=70+abs(u)
        box(99+u,y,1,81-y,L)
        box(99+u,y+2,1,79-y,W)
    box(96,80,7,1,W)


def pine(x, y, height, ink):
    line(ink,x,y-height,x,y)
    for j in range(3,height-2,4):
        span=1+(j+rng.randrange(4))//4
        b=y-height+j
        for side in (-1,1):
            shape(ink, x,b-4, x+side*span,b+1, x,b-1)
            if j>5 and rng.randrange(3):
                dot(x+side*(span-1),b+1,ink)
            if span>1:
                dot(x+side*span,b+2,ink)


def valley():
    # Bridge deck and a tapering row of stone arches in perspective.
    for x in range(42,101):
        y=81+(100-x)//6
        box(x,y,1,4,K)
        dot(x,y+1,L)
    for a,b in [(43,61),(61,78),(78,90),(90,100)]:
        for x in range(a,b+1):
            y=81+(100-x)//6
            d=min(x-a,b-x)
            h=24 if d<2 else 1+max(0,(b-a)//2-d)**2//8
            box(x,y+4,1,h,K)
            if d<2 and x<=a+1:
                box(x,y+6,1,19,D)
        box(a,79+(100-a)//6,2,3,K)
    shape(K, 83,81, 106,78, 159,74, 159,115, 56,115, 57,110, 71,105,
          68,103, 78,99, 77,95, 81,93, 81,86)
    for x,y,w,h in [(90,84,12,6),(86,88,9,8),(101,83,16,13),(114,82,10,7),
                    (124,85,12,9),(110,90,8,9),(78,99,8,6),(139,88,6,7)]:
        shape(D,x,y, x+w,y-2, x+w//2,y+2, x-3,y+h, x,y+3, x-2,y+3)
        line(L,x,y,x+w//2,y-1)
        for u in range(3):
            dot(x-u,y+h+u,D)
    for x in range(148,165,3):
        pine(x,78,8+rng.randrange(11),K)
    # Facets below the outer walls.
    shape(D, 151,83, 142,88, 139,96, 145,91, 150,90)
    shape(D, 111,96, 103,99, 95,108, 103,104)
    line(D,119,87,111,96,115,94)
    line(D,101,88,96,91,89,100)
    line(L,89,89,86,90,83,94)
    for x,y in ((135,84),(130,89),(149,86),(99,88),(98,93),(104,93),(122,87)):
        line(D,x,y,x-2,y+3)
    # Pines in the ravine. The black foreground joins the menu below.
    for x in range(0,83,3):
        pine(x,114,rng.randint(7,13),D)
    for x,y,h in [(1,95,33),(9,94,18),(15,95,25),(21,95,11),(47,95,10),
                  (159,98,44),(149,101,23),(135,105,20),(117,109,13)]:
        pine(x,y,h,K)
    shape(K,0,88, 25,91, 34,94, 42,92, 54,89, 48,94, 42,98, 50,104,
          69,111, 88,108, 136,98, 159,83, 159,115, 0,115)
    shape(D,4,95, 35,93, 53,90, 43,96, 20,99)
    line(L,10,94,25,93,34,93,54,89)
    line(W,28,93,36,93,46,91)
    for i in range(5):
        x,y=35-4*i,96+3*i
        box(x,y,11+i*2,1,D if i else L)
        box(x+6+i*2,y+1,8-i,1,D)
    for x in (2,9,16,56,65,73,87,148,155):
        pine(x,115,rng.randrange(6,12),K)


def title():
    # Stroke coordinates in two 38-unit em squares. Keep the small counters
    # open, then shear both glyphs by the same amount and shade their edges.
    face = Image.new("1", (77,38))
    brush=ImageDraw.Draw(face)
    def cut(*pts):
        brush.polygon(pts,1)

    # 魔
    cut(18,0,23,1,24,3,21,4)
    cut(5,3,8,5,8,17,7,25,5,30,0,35,4,27,5,20)
    cut(6,4,30,4,33,2,36,5,7,6)
    for x in (15,27):
        cut(x-1,7,x+1,8,x+1,16,x-1,16)
        cut(x-5,10,x+3,9,x+4,8,x+5,10,x-4,10)
        cut(x,10,x-1,13,x-6,16,x-3,12)
        cut(x+1,11,x+5,14,x+4,15)
    cut(19,17,22,17,20,19,16,19)
    cut(11,18,13,19,13,27,11,28)
    cut(12,19,28,19,30,17,32,19,30,20,30,26,28,27,28,20,12,20)
    cut(13,22,29,22,29,22,13,22)
    cut(13,25,29,25,29,26,13,26)
    cut(19,20,21,20,21,25,19,29,15,33,8,35,3,36,11,32,16,28,19,24)
    cut(22,26,24,26,24,32,26,33,32,33,34,28,35,32,37,34,33,35,24,35,22,33)
    cut(28,27,30,27,27,30,31,29,31,31,25,31)
    cut(30,28,33,30,32,31)
    # 塔
    cut(45,3,49,5,47,7,47,26,45,27)
    cut(40,13,50,12,52,10,54,13,41,14)
    cut(39,28,53,22,47,27,41,31)
    cut(52,6,71,5,73,3,76,6,53,7)
    cut(56,1,59,2,59,10,57,10)
    cut(67,0,70,1,68,8,66,10)
    cut(62,10,65,12,58,18,50,22,55,17)
    cut(64,12,69,15,76,18,72,20,67,17)
    cut(57,20,66,20,68,19,69,21,58,21)
    cut(55,23,57,24,57,34,55,36)
    cut(56,24,68,24,70,22,73,24,71,26,71,34,69,36,69,25,57,25)
    cut(57,32,69,31,69,33,57,33)
    for y in range(face.height):
        for x in range(face.width):
            if face.getpixel((x,y)):
                u,v=x+5+(37-y)//8,y+12
                if y>23 or x>38:
                    dot(u+1,v+1,D)
                dot(u,v, W if y<30 or face.getpixel((x,y+1)) else L)


def main():
    night()
    ridges()
    fortress()
    valley()
    title()
    assert sky.getextrema()==(0,3)
    packed=[]
    for y in range(HEIGHT):
        row=sky.crop((0,y,WIDTH,y+1)).tobytes()
        packed.append([a<<6|b<<4|c<<2|d for a,b,c,d in zip(*[iter(row)]*4)])
    lines=["/* Generated by tools/generate_title.py. Four pixels per byte, high bits first. */",
           f"enum {{ TITLE_HEIGHT = {HEIGHT} }};",
           "static const unsigned char title_scene[TITLE_HEIGHT][40] = {"]
    lines.extend("    {"+",".join(map(str,r))+"}," for r in packed)
    (ROOT/"src/title_scene.h").write_text("\n".join(lines+["};",""]),encoding="utf8")


if __name__=="__main__":
    main()
