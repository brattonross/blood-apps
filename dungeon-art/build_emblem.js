const scene = C.scene;
scene.render.engine = 'CYCLES';
scene.cycles.samples = 112;
scene.cycles.use_denoising = true;
scene.cycles.device = 'GPU';
scene.render.resolution_x = 768;
scene.render.resolution_y = 768;
scene.render.resolution_percentage = 100;
scene.render.image_settings.file_format = 'PNG';
scene.render.image_settings.color_mode = 'RGBA';
scene.render.film_transparent = true;
scene.view_settings.look = 'AgX - Medium High Contrast';

function makeStone() {
  const m = D.materials.new('EmblemStone');
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = 0.66;
  bsdf.inputs.get('Specular IOR Level').default_value = 0.5;
  const coord = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 3.2;
  n.inputs.get('Detail').default_value = 8.0;
  n.inputs.get('Roughness').default_value = 0.7;
  nt.links.new(coord.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [0.025, 0.022, 0.020, 1];
  ramp.color_ramp.elements[1].position = 0.76;
  ramp.color_ramp.elements[1].color = [0.16, 0.142, 0.120, 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const f = nt.nodes.new('ShaderNodeTexNoise');
  f.inputs.get('Scale').default_value = 22.0;
  f.inputs.get('Detail').default_value = 6.0;
  const c2 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c2.outputs.get('Object'), f.inputs.get('Vector'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.55;
  b.inputs.get('Distance').default_value = 0.08;
  nt.links.new(f.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}
function makeMetal(name, col, rough) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [col[0], col[1], col[2], 1];
  bsdf.inputs.get('Metallic').default_value = 0.94;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 18.0;
  n.inputs.get('Detail').default_value = 6.0;
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.26;
  b.inputs.get('Distance').default_value = 0.04;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}
function makeRune() {
  const m = D.materials.new('EmblemRune');
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [0.03, 0.015, 0.005, 1];
  bsdf.inputs.get('Roughness').default_value = 0.5;
  bsdf.inputs.get('Emission Color').default_value = [1.0, 0.27, 0.035, 1];
  bsdf.inputs.get('Emission Strength').default_value = 1.9;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

const stone = makeStone();
const brass = makeMetal('AgedBrass', [0.20, 0.135, 0.06], 0.46);
const iron = makeMetal('BlackIron', [0.07, 0.065, 0.06], 0.34);
const rune = makeRune();

function assign(ob, mat) { ob.data.materials.append(mat); return ob; }

function addCube(name, loc, half, mat, bevel, rot) {
  bpy.ops.mesh.primitive_cube_add({location: loc, rotation: rot || [0, 0, 0], scale: half});
  const ob = C.active_object;
  ob.name = name;
  if (bevel && bevel > 0) {
    const m = ob.modifiers.new('Bevel', 'BEVEL');
    m.width = bevel;
    m.segments = 2;
    m.limit_method = 'ANGLE';
  }
  if (mat) assign(ob, mat);
  return ob;
}
function bar(name, x1, y1, x2, y2, width, depth, z, mat) {
  const dx = x2 - x1, dy = y2 - y1;
  const len = Math.sqrt(dx * dx + dy * dy);
  const ang = Math.atan2(dy, dx);
  return addCube(name, [(x1 + x2) * 0.5, (y1 + y2) * 0.5, z], [len * 0.5, width * 0.5, depth * 0.5], mat, 0.012, [0, 0, ang]);
}

bpy.ops.mesh.primitive_cylinder_add({vertices: 72, radius: 1.0, depth: 0.18, location: [0, 0, 0]});
const disc = C.active_object;
disc.name = 'GuildMedallion';
assign(disc, stone);
const bev = disc.modifiers.new('Bevel', 'BEVEL');
bev.width = 0.035;
bev.segments = 3;
const dtex = D.textures.new('MedalDisplace', 'CLOUDS');
dtex.noise_scale = 0.35;
const dsp = disc.modifiers.new('Displace', 'DISPLACE');
dsp.texture = dtex;
dsp.strength = 0.02;

bpy.ops.mesh.primitive_torus_add({major_radius: 0.885, minor_radius: 0.062, major_segments: 72, minor_segments: 12, location: [0, 0, 0.105]});
assign(C.active_object, brass).name = 'OuterRim';
bpy.ops.mesh.primitive_torus_add({major_radius: 0.66, minor_radius: 0.026, major_segments: 64, minor_segments: 8, location: [0, 0, 0.102]});
assign(C.active_object, iron).name = 'InnerRing';
bpy.ops.mesh.primitive_torus_add({major_radius: 0.47, minor_radius: 0.018, major_segments: 56, minor_segments: 8, location: [0, 0, 0.102]});
assign(C.active_object, iron).name = 'GlyphRing';

for (let i = 0; i < 8; i++) {
  const a = i / 8 * Math.PI * 2 + Math.PI / 8;
  bpy.ops.mesh.primitive_ico_sphere_add({subdivisions: 2, radius: 0.042, location: [Math.cos(a) * 0.94, Math.sin(a) * 0.94, 0.13]});
  assign(C.active_object, iron).name = 'Rivet_' + i;
}

for (let i = 0; i < 12; i++) {
  const a = i / 12 * Math.PI * 2;
  const r1 = 0.70, r2 = 0.83;
  bar('RingTick_' + i, Math.cos(a) * r1, Math.sin(a) * r1, Math.cos(a) * r2, Math.sin(a) * r2, 0.052, 0.045, 0.108, i % 3 === 0 ? rune : iron);
}

const zr = 0.118;
bar('ArchL1', -0.25, -0.28, -0.25, 0.10, 0.085, 0.055, zr, rune);
bar('ArchL2', -0.25, 0.10, 0.0, 0.34, 0.085, 0.055, zr, rune);
bar('ArchR2', 0.0, 0.34, 0.25, 0.10, 0.085, 0.055, zr, rune);
bar('ArchR1', 0.25, 0.10, 0.25, -0.28, 0.085, 0.055, zr, rune);
bar('Dia1', 0.0, 0.09, 0.125, -0.045, 0.062, 0.05, zr, rune);
bar('Dia2', 0.125, -0.045, 0.0, -0.18, 0.062, 0.05, zr, rune);
bar('Dia3', 0.0, -0.18, -0.125, -0.045, 0.062, 0.05, zr, rune);
bar('Dia4', -0.125, -0.045, 0.0, 0.09, 0.062, 0.05, zr, rune);
addCube('CenterMark', [0, -0.045, zr], [0.035, 0.035, 0.028], rune, 0.008, [0, 0, Math.PI / 4]);

for (const [side] of [[-1], [1]]) {
  for (let s = 0; s < 3; s++) {
    const y = -0.22 + s * 0.15;
    bar('SideTickL' + side + '_' + s, side * 0.36, y, side * 0.42, y + 0.07, 0.042, 0.042, 0.11, rune);
  }
}

function aimLight(name, loc, target, color, energy, size) {
  bpy.ops.object.light_add({type: 'AREA', location: loc});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  ob.data.size = size;
  const dir = new Vector(target).sub(new Vector(loc)).normalize();
  ob.rotation_euler = dir.to_track_quat('-Z', 'Y').to_euler();
  return ob;
}
aimLight('Key', [-2.8, -2.4, 3.0], [0, 0, 0.1], [1.0, 0.50, 0.18], 330, 1.4);
aimLight('Fill', [2.8, 1.8, 2.6], [0, 0, 0.1], [0.32, 0.50, 0.92], 170, 2.6);
aimLight('Rim', [1.4, 2.8, 1.8], [0, 0, 0.1], [1.0, 0.38, 0.12], 110, 1.5);

const world = D.worlds.new('EmblemWorld');
scene.world = world;
world.use_nodes = true;
const wn = world.node_tree;
wn.nodes.clear();
const wo = wn.nodes.new('ShaderNodeOutputWorld');
const wb = wn.nodes.new('ShaderNodeBackground');
wb.inputs.get('Color').default_value = [0.015, 0.018, 0.028, 1];
wb.inputs.get('Strength').default_value = 0.32;
wn.links.new(wb.outputs.get('Background'), wo.inputs.get('Surface'));

const cam = D.objects.new('EmblemCam', D.cameras.new('EmblemCam'));
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [0, 0, 4.5];
cam.rotation_euler = [0, 0, 0];
cam.data.type = 'ORTHO';
cam.data.ortho_scale = 2.32;

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_emblem.blend'});
return {objects: D.objects.length};
