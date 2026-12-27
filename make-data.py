"""Packs the game's data for the page: DaveLearn's data.py, plus what the newer engine's map generator reads."""
import os, shutil, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(H, 'dave', 'web')); sys.dont_write_bytecode = True
import data
old = data.listing
def listing(root, sub):                      # base.pack also takes the map generator's files
    yield from old(root, sub)
    if sub == 'misc':
        for n in ('map_templates.yaml', 'maze_templates.yaml', 'wfc_templates.toml'): yield n, open(os.path.join(root, n), 'rb').read()
        yield from old(root, 'Tiles')
data.listing = listing
out = os.path.join(H, 'site'); shutil.rmtree(os.path.join(out, 'data'), ignore_errors=True); os.makedirs(out, exist_ok=True)
c = data.build(os.path.join(H, 'gamedata'), out)
print({k: len(v) for k, v in c.items()})
import json                                  # the engine knows one weapon more than the 1.0.3 menu, the sentry: nobody gets it
p = os.path.join(out, 'content.json'); c = json.load(open(p)); c['weapons'] = {k: [x.ljust(60, '0') for x in v] for k, v in c['weapons'].items()}
json.dump(c, open(p, 'w'), ensure_ascii=False, separators=(',', ':'))
