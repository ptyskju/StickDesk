# The labrador, one character per pixel; gen.py turns it into sprites.h. Fur: o outline, b base, l light, s shade, e ear, E ear shade, n black, w glint, t tongue, c collar, y tag
# Sweater: G base, H light, D dark, O outline.  Jacket: Y base, Z light, X dark, R reflective, K outline
def mirror(rows): return [r+r[::-1] for r in rows]

SIT_HALF = [
"........oooo",
"......oobbll",
".....obbblll",
"....oobbbbll",
"...oeobbbbbb",
"..oeeobbbbbb",
".oeeeobbbbbb",
".oeeeobnnbbb",
".oeeEobnnbbl",
".oeeEosnnbll",
".oeEEosbblll",
".oeEo.osllnn",
"..oo..osllnn",
"......osllln",
".......osloo",
"........osll",
".......occoo",
"......obcccc",
".....osbbccc",
".....obbbbll",
"....osbbblll",
"....obbbblll",
"...osbbsbbll",
"..osbbosbbbl",
"..obbbosbbbs",
"..obbbosbbbo",
"..obbbosbbbo",
"..osbbosllbo",
"...oooosllso",
".......ooooo",
]
SIT = mirror(SIT_HALF)
for y,r in ((7,'w'),):
    SIT[y]=SIT[y][:7]+'w'+SIT[y][8:15]+'w'+SIT[y][16:]

# tail, added on the right (4 extra columns)
SIT = [r+"....." for r in SIT]
def put(rows,x,y,s):
    r=rows[y]; rows[y]=r[:x]+"".join(b if a==" " else a for a,b in zip(s,r[x:x+len(s)]))+r[x+len(s):]
put(SIT,24,18,"oo   ")
put(SIT,23,19,"obbo  ")
put(SIT,23,20,"obbbo ")
put(SIT,23,21,".obbo ")
put(SIT,22,22,".obbbo")
put(SIT,21,23,"oobbbo ")
put(SIT,21,24,"obbbso ")
put(SIT,21,25,"obbso  ")
put(SIT,21,26,"obso   ")
put(SIT,21,27,"ooo   ")
SIT[23]=SIT[23][:29]; 
SIT=[ (r+"."*29)[:29] for r in SIT]

SIT_SWEATER_HALF = [
"............",]*16+[
".......OHHHH",
"......OHDHDH",
".....OGHHHHH",
".....OGGDGGG",
"....OGGGGGGG",
"....OGDGGGDG",
"...ODGGOGGGG",
"...OGGGOGGGG",
"....OOOODGGG",
".......OHDHD",
".......OOOOO",
"............",
"............",
"............",
]
SIT_JACKET_HALF = [
"............",]*15+[
".......KKKHH",
"......KZZZKH",
".....KYYZZZK",
".....KYYYZZK",
"....KYYYYYYK",
"....KYYYYYYK",
"....KRRRRRRK",
"...KXYYKYYYK",
"...KYYYKYYYK",
"...KRRRKRRRK",
"....KKKKYYYK",
".......KKKKK",
"............",
"............",
"............",
]
def pad(rows,w): return [ (r+"."*w)[:w] for r in rows]
SIT_SWEATER = pad(mirror(SIT_SWEATER_HALF),29)
SIT_JACKET = pad(mirror(SIT_JACKET_HALF),29)

SIT_TONGUE = ["."*29]*14+[".........oottttoo..........."[:29].ljust(29,"."),"..........ottto"[:29].ljust(29,"."),"...........ttt"[:29].ljust(29,".")]+["."*29]*13

# ---- walking, facing right, 34 wide
def cut(rows,x,n): return [r[:x]+r[x+n:] for r in rows]      # shorten the back
WALK_TOP = cut([
"............................ooooo.......",
"..........................oobbbbbo......",
".........................obbbbbbbbo.....",
".........................obbbbbbbbbo....",
"........................ooobbbbbwnbo....",
".......................oeeeobbbbnnbooo..",
"oo.....................oeeeobbbbbbbllnn.",
"obo...................oeeeEobbbbbllllnno",
"obbo..................oeeeEobbbblllllllo",
".obbo.................oeeEEobbbbllooooo.",
".obbbo................oeEEobbbbbllllo...",
"..obbbo................ooobcbbbboooo....",
"...obbbboooooooooooooooobbbcccbbo.......",
"....obbbbbbbbbbbbbbbbbbbbbbbcccco.......",
".....obbbbbbbbbbbbbbbbbbbbbbbbbbbo......",
".....obbbbbbbbbbbbbbbbbbbbbbbbbbbo......",
".....obbbbbbbbbbbbbbbbbbbbbbbbllbo......",
".....obbbbbbbbbbbbbbbbbbbbbbbbllbo......",
".....obbbbbbbbbbbbbbbbbbbbbbbbllbo......",
".....obbbbbbsbbbbbbbbbbbbbsbbblbbo......",
".....obbbbbbsssssssssssssssbbbbbo.......",
".....obbbbbsoooooooooooooosbbbbbo.......",
],12,6)
LEG_A = [
"....obbbbbsso......obbbbbso.......",
"....obbbbosso......obbbbosso......",
"...obbbbo.osso....obbbbo.osso.....",
"...obbbo...osso...obbbo...osso....",
"...obbbo...osso...obbbo...osso....",
"...ollbbo..olsso..ollbbo..olsso...",
"...oooooo..ooooo..oooooo..ooooo...",
]
LEG_B = [
".....osbbbso.......osbbbbo........",
"......obbbso.......osbbbo.........",
"......obbbso........obbbo.........",
"......osbbo.........obbbo.........",
"......osbbo.........obbbo.........",
"......ollbbo........ollbbo........",
"......oooooo........oooooo........",
]
WALK_A = pad(WALK_TOP+LEG_A,34)
WALK_B = pad(WALK_TOP+LEG_B,34)
WALK_SWEATER = pad(["."*34]*11+[
"...................OHHO...........",
".........OOOOOOOOOOHDHDHO.........",
"........OHDGGGGGGGGGHDHDHO........",
"........ODHGGDGGGDGGGHHHHGO.......",
"........OHDGGGGGGGGGGGGGGGO.......",
"........ODHGDGGGDGGGDGGGDGO.......",
"........OHDGGGGGGGGGGGGGGGO.......",
"........ODHGGDGGGDGGGDGGGDO.......",
"........OHDGGGGGGGGGGGGGGGO.......",
"........OODDDDDDDDDDDGGGGO........",
"..........OOOOOOOOOODGGGGO........",
"...................OHDHDHO........",
"...................OOOOOOO........",
]+["."*34]*5,34)
WALK_JACKET = pad(["."*34]*10+[
"...................KKKK...........",
"..................KZZZHKK.........",
".........KKKKKKKKKKYZZZHHK........",
"........KZZZZZRRZZZZYYYZZK........",
".......KYYYYYYRRYYYYYYYYYYK.......",
".......KYYYYYYRRYYYYYYYYYYK.......",
".......KRRRRRRRRRRRRRRRRRRK.......",
".......KYYYYYYRRYYYYYYYYYYK.......",
".......KYYYYYYRRYYYYYYYYYXK.......",
".......KXXXXXXRRXXXXYYYYYXK.......",
"........KKKKKKKKKKKKYYYYXK........",
"...................KRRRRRK........",
"...................KYYYYXK........",
"...................KKKKKKK........",
]+["."*34]*5,34)

# ---- close-up head and chest, 32 wide
HEAD_HALF = [
"..........oooooo",
".......ooobbbbll",
"......obbbbbllll",
".....obbbbbbblll",
"...ooobbbbbbbbbb",
"..oeeobbbbbbbbbb",
".oeeeobbbssbbbbb",
".oeeeeobbbbbbbbb",
"oeeeeeobbbbbbbbb",
"oeeeeeobbnnnbbbb",
"oeeeeEobbnnnbbbb",
"oeeeeEobbnnnbbbl",
"oeeeeEobbnnnbbll",
"oeeeEEosbbbbblll",
"oeeeEEosbbbbllll",
"oeeEEo.osbblnnnn",
".oeEEo.osbllnnnn",
".oeEo..osblllnnn",
"..oo...osbllllnn",
"........oslollln",
"........oslollln",
".........osloooo",
"..........osssll",
"...........ooooo",
]
HEAD = mirror(HEAD_HALF)
HEAD = [list(r) for r in HEAD]
for x in (9,20): HEAD[9][x]='w'
HEAD[16][13]=HEAD[16][14]='g'
HEAD = ["".join(r) for r in HEAD]
HEAD_TONGUE = ["."*32]*21+["............oottttoo............",".............ottttо.............".replace("о","o"),".............ottttо.............".replace("о","o"),"..............oooo.............."]
CHEST_HALF = [
".........occcccc",
"........obcccccc",
".......obbbccccy",
"......obbbbbblyy",
".....obbbbbbllyy",
"....obbbbbbbblll",
"....obbbbbbbllll",
"...obbbbbbbbllll",
"...obbbbbbbbllll",
]
CHEST=mirror(CHEST_HALF)
CHEST_SWEATER=mirror([
"........OHHHHHHH",
".......OHDHDHDHD",
".......OHDHDHDHD",
"......OGHHHHHHHH",
".....OGGGGGGGGGG",
"....OGGDGGGDGGGD",
"....OGGGGGGGGGGG",
"...OGGGGDGGGDGGG",
"...OGGGGGGGGGGGG",
])
CHEST_JACKET=mirror([
"......KKKKKKHDHD",
".....KZZZZZZKKHD",
".....KYYYYZZZZKH",
"....KYYYYYYZZZZK",
"....KYYYYYYYYYYK",
"...KYYYYYYYYYYYK",
"...KRRRRRRRRRRRK",
"...KRRRRRRRRRRRK",
"..KYYYYYYYYYYYYK",
])
