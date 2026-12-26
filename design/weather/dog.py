# The labrador, one character per pixel; gen.py turns it into sprites.h. Fur: o outline, b base, l light, s shade, e ear, E ear shade, n black, w glint, c collar, y tag
# Sweater: G base, H light, D dark, O outline.  Jacket: Y base, Z light, X dark, R reflective, K outline
def pad(rows,w): return [ (r+"."*w)[:w] for r in rows]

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
"....obbbbbbbbbbbbbbbbbbbbbbbccyco.......",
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
WALK_SWEATER = pad(["."*34]*12+[
".........OOOOOOOOOOO..............",
"........OHDGGGGGGGGGHOO...........",
"........ODHGGDGGGDGGGHDHDHO.......",
"........OHDGGGGGGGGGGGHHHGO.......",
"........ODHGDGGGDGGGDGGGDGO.......",
"........OHDGGGGGGGGGGGGGGGO.......",
"........ODHGGDGGGDGGGDGGGDO.......",
"........OHDGGGGGGGGGGGGGGGO.......",
"........OODDDDDDDDDDDGGGGO........",
"..........OOOOOOOOOODGGGGO........",
"...................OHDHDHO........",
"...................OOOOOOO........",
]+["."*34]*5,34)
WALK_JACKET = pad(["."*34]*12+[
".........KKKKKKKKKKKK.............",
"........KZZZXZZZXZZZXHHKy.........",
".......KYYYYXYYYXYYYXYHHHHK.......",
".......KYYYYXYYYXYYYXYYYXYK.......",
".......KYYYYXYYYXYYYXYYYXYK.......",
".......KYYYYXYYYXYYYXYYYXYK.......",
".......KYYYYXYYYXYYYXYYYXYK.......",
".......KRRRRRRRRRRRRYYYYXYK.......",
".......KXXXXXXXXXXXXYYYYXXK.......",
"........KKKKKKKKKKKKYYYYXK........",
"...................KRRRRRK........",
"...................KXXXXXK........",
"...................KKKKKKK........",
]+["."*34]*4,34)
