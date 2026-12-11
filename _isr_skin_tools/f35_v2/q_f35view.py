# q_f35view.py -- blender -b --python q_f35view.py -- <mdl> <out prefix> : F-35 views with one-sided faces, as the game draws them
import bpy, sys, importlib
from mathutils import Vector
A = sys.argv[sys.argv.index("--") + 1:]; mdl, pre = A[:2]
bpy.ops.wm.read_factory_settings(use_empty=True)
P = 'bl_ext.user_default.gemwerk_io'; bpy.ops.preferences.addon_enable(module=P)
im = importlib.import_module(P + '.import_mdl')
root, warn = im.import_mdl(bpy.context, mdl, show_volumes=False, import_animations=False)
sc = bpy.context.scene
for o in bpy.data.objects:
    if o.gem.role == 'VOLUME': o.hide_render = True
bpy.context.view_layer.update()
sc.render.engine = 'BLENDER_WORKBENCH'; sh = sc.display.shading; sh.light = 'STUDIO'; sh.color_type = 'TEXTURE'; sh.show_backface_culling = True
w = bpy.data.worlds.new('w'); w.color = (0.32, 0.36, 0.30); sc.world = w; sc.view_settings.view_transform = 'Standard'
cam = bpy.data.cameras.new('c'); co = bpy.data.objects.new('c', cam); sc.collection.objects.link(co); sc.camera = co; cam.clip_start = 1; cam.clip_end = 5000
VIEWS = (  # name, target, direction to the camera, distance, lens, up, resolution
    ('top', (0, 0, 50), (0.0, 0.0, 1.0), 560, 50, (1, 0, 0), (900, 900)),
    ('cockpit', (75, 0, 65), (0.35, 0.0, 1.0), 120, 50, (1, 0, 0), (700, 700)),
    ('canopy', (75, 0, 70), (0.35, 0.0, 1.0), 190, 50, (1, 0, 0), (700, 700)),
    ('bottom', (0, 0, 40), (0.0, 0.0, -1.0), 900, 50, (1, 0, 0), (900, 900)),
    ('left', (10, 0, 55), (0.15, 1.0, 0.25), 650, 50, (0, 0, 1), (1000, 560)),
    ('right', (10, 0, 55), (0.15, -1.0, 0.25), 650, 50, (0, 0, 1), (1000, 560)),
)
GLASS = [o for o in bpy.data.objects if o.type == 'MESH' and o.name.lower().startswith('glass')]
print('glass meshes', [o.name for o in GLASS])
for nm, tgt, d, dist, lens, up, res in VIEWS:
    for o in GLASS: o.hide_render = (nm == 'cockpit')   # the game's canopy glass is see-through: show what lies under it
    d = Vector(d).normalized(); co.location = Vector(tgt) + d * dist; cam.lens = lens
    fwd = -d; upv = Vector(up); right = fwd.cross(upv).normalized(); upv = right.cross(fwd).normalized()
    from mathutils import Matrix
    M = Matrix((right, upv, -fwd)).transposed(); co.rotation_euler = M.to_euler()
    sc.render.resolution_x, sc.render.resolution_y = res
    bpy.context.view_layer.update(); sc.render.filepath = pre + '_' + nm + '.png'; bpy.ops.render.render(write_still=True)
print("DONE", len([o for o in bpy.data.objects if o.type == 'MESH']), "meshes")
