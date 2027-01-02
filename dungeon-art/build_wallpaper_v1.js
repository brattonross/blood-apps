const scene = C.scene;
scene.render.engine = 'CYCLES';
scene.cycles.samples = 96;
scene.cycles.use_denoising = true;
scene.cycles.device = 'GPU';
scene.render.resolution_x = 3440;
scene.render.resolution_y = 1440;
scene.render.resolution_percentage = 100;
scene.render.image_settings.file_format = 'PNG';
scene.render.film_transparent = false;
scene.view_settings.look = 'AgX - Medium High Contrast';
scene.view_settings.exposure = -0.15;

let seed = 1337;
function rnd() {
  seed = (seed * 1664525 + 1013904223) >>> 0;
  return seed / 4294967296;
}
function rr(a, b) { return a + rnd() * (b - a); }

function stoneMat(name, tint, rough, bump, scale) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = rough;
  bsdf.inputs.get('Specular IOR Level').default_value = 0.45;

  const coord = nt.nodes.new('ShaderNodeTexCoord');
  const big = nt.nodes.new('ShaderNodeTexNoise');
  big.noise_dimensions = '3D';
  big.inputs.get('Scale').default_value = scale;
  big.inputs.get('Detail').default_value = 8.0;
  big.inputs.get('Roughness').default_value = 0.62;
  nt.links.new(coord.outputs.get('Object'), big.inputs.get('Vector'));

  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.32;
  ramp.color_ramp.elements[0].color = [tint[0] * 0.28, tint[1] * 0.26, tint[2] * 0.24, 1];
  ramp.color_ramp.elements[1].position = 0.74;
  ramp.color_ramp.elements[1].color = [tint[0], tint[1], tint[2], 1];
  nt.links.new(big.outputs.get('Fac'), ramp.inputs.get('Fac'));

  const vor = nt.nodes.new('ShaderNodeTexVoronoi');
  vor.feature = 'DISTANCE_TO_EDGE';
  vor.inputs.get('Scale').default_value = scale * 0.85;
  const c2 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c2.outputs.get('Object'), vor.inputs.get('Vector'));
  const vramp = nt.nodes.new('ShaderNodeValToRGB');
  vramp.color_ramp.elements[0].position = 0.005;
  vramp.color_ramp.elements[0].color = [0.02, 0.02, 0.02, 1];
  vramp.color_ramp.elements[1].position = 0.085;
  vramp.color_ramp.elements[1].color = [1, 1, 1, 1];
  nt.links.new(vor.outputs.get('Distance'), vramp.inputs.get('Fac'));

  const mix = nt.nodes.new('ShaderNodeMix');
  mix.data_type = 'RGBA';
  mix.blend_type = 'MULTIPLY';
  mix.inputs.get('Factor').default_value = 0.72;
  nt.links.new(ramp.outputs.get('Color'), mix.inputs.get('A'));
  nt.links.new(vramp.outputs.get('Color'), mix.inputs.get('B'));
  nt.links.new(mix.outputs.get('Result'), bsdf.inputs.get('Base Color'));

  const fine = nt.nodes.new('ShaderNodeTexNoise');
  fine.noise_dimensions = '3D';
  fine.inputs.get('Scale').default_value = scale * 5.0;
  fine.inputs.get('Detail').default_value = 6.0;
  fine.inputs.get('Roughness').default_value = 0.72;
  const c3 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c3.outputs.get('Object'), fine.inputs.get('Vector'));
  const bumpNode = nt.nodes.new('ShaderNodeBump');
  bumpNode.inputs.get('Strength').default_value = bump;
  bumpNode.inputs.get('Distance').default_value = 0.09;
  nt.links.new(fine.outputs.get('Fac'), bumpNode.inputs.get('Height'));
  nt.links.new(bumpNode.outputs.get('Normal'), bsdf.inputs.get('Normal'));

  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function metalMat(name) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [0.085, 0.078, 0.070, 1];
  bsdf.inputs.get('Metallic').default_value = 0.92;
  bsdf.inputs.get('Roughness').default_value = 0.42;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 28.0;
  n.inputs.get('Detail').default_value = 5.0;
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.22;
  b.inputs.get('Distance').default_value = 0.03;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function glowMat(name, col, strength) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [0.01, 0.01, 0.01, 1];
  bsdf.inputs.get('Roughness').default_value = 0.6;
  bsdf.inputs.get('Emission Color').default_value = [col[0], col[1], col[2], 1];
  bsdf.inputs.get('Emission Strength').default_value = strength;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function flameMat(name) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [0.02, 0.01, 0.0, 1];
  bsdf.inputs.get('Roughness').default_value = 0.8;
  const coord = nt.nodes.new('ShaderNodeTexCoord');
  const noise = nt.nodes.new('ShaderNodeTexNoise');
  noise.noise_dimensions = '3D';
  noise.inputs.get('Scale').default_value = 7.0;
  noise.inputs.get('Detail').default_value = 4.0;
  nt.links.new(coord.outputs.get('Object'), noise.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.30;
  ramp.color_ramp.elements[0].color = [0.90, 0.16, 0.01, 1];
  ramp.color_ramp.elements[1].position = 0.72;
  ramp.color_ramp.elements[1].color = [1.0, 0.64, 0.21, 1];
  nt.links.new(noise.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Emission Color'));
  bsdf.inputs.get('Emission Strength').default_value = 4.5;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

const stone = stoneMat('DungeonStone', [0.19, 0.175, 0.155], 0.82, 0.55, 2.4);
const stoneDark = stoneMat('DungeonStoneDark', [0.105, 0.100, 0.095], 0.78, 0.45, 2.0);
const floorMat = stoneMat('DungeonFloor', [0.13, 0.125, 0.12], 0.38, 0.40, 3.1);
const iron = metalMat('DungeonIron');
const emberMat = glowMat('EmberCore', [1.0, 0.32, 0.06], 2.2);
const runeMat = glowMat('RuneAmber', [1.0, 0.42, 0.12], 0.85);
const portalMat = glowMat('PortalGlow', [1.0, 0.28, 0.06], 0.85);
const flame = flameMat('TorchFlame');
function addArea(name, loc, rot, color, energy, size) {
  bpy.ops.object.light_add({type: 'AREA', location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  ob.data.size = size;
  return ob;
}

function assign(ob, mat) {
  ob.data.materials.append(mat);
  return ob;
}

function addCube(name, loc, half, mat, bevel, rot, disp) {
  bpy.ops.mesh.primitive_cube_add({location: loc, rotation: rot || [0, 0, 0], scale: half});
  const ob = C.active_object;
  ob.name = name;
  if (bevel && bevel > 0) {
    const m = ob.modifiers.new('Bevel', 'BEVEL');
    m.width = bevel;
    m.segments = 2;
    m.limit_method = 'ANGLE';
  }
  if (disp && disp > 0) {
    const tex = D.textures.new(name + '_tex', 'CLOUDS');
    tex.noise_scale = 0.55;
    tex.noise_depth = 2;
    const dm = ob.modifiers.new('Displace', 'DISPLACE');
    dm.texture = tex;
    dm.strength = disp;
    dm.texture_coords = 'GLOBAL';
  }
  if (mat) assign(ob, mat);
  return ob;
}

function addCyl(name, loc, radius, depth, verts, mat, rot) {
  bpy.ops.mesh.primitive_cylinder_add({vertices: verts, radius: radius, depth: depth, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  if (mat) assign(ob, mat);
  return ob;
}

function addSphere(name, loc, radius, mat, scale) {
  bpy.ops.mesh.primitive_ico_sphere_add({subdivisions: 2, radius: radius, location: loc});
  const ob = C.active_object;
  ob.name = name;
  if (scale) ob.scale = scale;
  if (mat) assign(ob, mat);
  return ob;
}

function addTorus(name, loc, major, minor, rot, mat) {
  bpy.ops.mesh.primitive_torus_add({major_radius: major, minor_radius: minor, major_segments: 28, minor_segments: 8, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  if (mat) assign(ob, mat);
  return ob;
}

function addLight(name, loc, color, energy, radius) {
  bpy.ops.object.light_add({type: 'POINT', location: loc});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  ob.data.shadow_soft_size = radius || 0.18;
  return ob;
}

for (let ix = 0; ix < 6; ix++) {
  for (let iy = 0; iy < 15; iy++) {
    const x = -4.6 + ix * 1.84 + rr(-0.02, 0.02);
    const y = -10 + iy * 1.86 + rr(-0.02, 0.02);
    const hz = rr(0.11, 0.16);
    addCube('Slab_' + ix + '_' + iy, [x, y, -hz + rr(-0.015, 0.012)], [0.86, 0.89, hz], floorMat, 0.035, [0, 0, rr(-0.012, 0.012)], 0.018);
  }
}

addCube('WallLeft', [-6.3, 3.0, 4.6], [0.5, 18.0, 4.7], stoneDark, 0.04, [0, 0, 0], 0.05);
addCube('WallRight', [6.3, 3.0, 4.6], [0.5, 18.0, 4.7], stoneDark, 0.04, [0, 0, 0], 0.05);
addCube('Ceiling', [0, 3.0, 9.55], [6.5, 18.0, 0.35], stoneDark, 0.04, [0, 0, 0], 0.06);

const pillarYs = [-4.0, 0.0, 4.0, 8.0, 12.0];
for (let i = 0; i < pillarYs.length; i++) {
  const y = pillarYs[i];
  for (const side of [-1, 1]) {
    const px = side * 4.65;
    addCube('Pillar_' + i + '_' + side, [px, y, 3.55], [0.42, 0.42, 3.1], stone, 0.07, [0, 0, rr(-0.02, 0.02)], 0.055);
    addCube('PillarBase_' + i + '_' + side, [px, y, 0.28], [0.62, 0.62, 0.28], stoneDark, 0.05, [0, 0, 0], 0.03);
    addCube('PillarCap_' + i + '_' + side, [px, y, 6.55], [0.66, 0.66, 0.30], stoneDark, 0.05, [0, 0, 0], 0.03);
    addCube('PillarBand_' + i + '_' + side, [px, y, 4.25], [0.49, 0.49, 0.14], stoneDark, 0.03, [0, 0, 0], 0.02);
  }
}

for (let i = 0; i < pillarYs.length; i++) {
  const y = pillarYs[i];
  const cx = 0.0;
  const cz = 4.55;
  const R = 4.55;
  const n = 11;
  for (let k = 0; k < n; k++) {
    const th = (k + 0.5) / n * Math.PI;
    const x = cx + R * Math.cos(th);
    const z = cz + R * Math.sin(th);
    const ry = Math.PI / 2 - th;
    addCube('Arch_' + i + '_' + k, [x, y, z], [0.66, 0.44, 0.26], stone, 0.05, [0, ry, 0], 0.045);
  }
}

addCube('FarWallLeft', [-4.05, 16.0, 4.8], [2.25, 0.55, 4.8], stoneDark, 0.05, [0, 0, 0], 0.05);
addCube('FarWallRight', [4.05, 16.0, 4.8], [2.25, 0.55, 4.8], stoneDark, 0.05, [0, 0, 0], 0.05);
addCube('FarWallTop', [0, 16.0, 7.65], [1.85, 0.55, 2.15], stoneDark, 0.05, [0, 0, 0], 0.05);
addCube('PortalLintel', [0, 15.35, 5.62], [2.05, 0.36, 0.28], stone, 0.04, [0, 0, 0], 0.03);
for (const side of [-1, 1]) {
  addCube('PortalJamb_' + side, [side * 1.72, 15.35, 2.7], [0.26, 0.36, 2.75], stone, 0.04, [0, 0, 0], 0.03);
}
const archR = 1.72;
for (let k = 0; k < 9; k++) {
  const th = (k + 0.5) / 9 * Math.PI;
  addCube('PortalArch_' + k, [archR * Math.cos(th), 15.36, 5.42 + archR * Math.sin(th) * 0.82], [0.36, 0.34, 0.19], stone, 0.035, [0, Math.PI / 2 - th, 0], 0.025);
}

for (let k = 0; k < 7; k++) {
  const bx = -1.5 + k * 0.5;
  addCyl('Portcullis_' + k, [bx, 15.85, 2.55], 0.045, 5.0, 8, iron, [0, 0, 0]);
}
for (const bz of [0.9, 2.3, 3.7, 4.6]) {
  addCyl('PortcullisBar_' + bz, [0, 15.85, bz], 0.055, 3.4, 8, iron, [0, Math.PI / 2, 0]);
}
addCube('PortalGlowPlane', [0, 18.0, 3.2], [2.6, 0.12, 3.4], portalMat, 0, [0, 0, 0], 0);

const torchYs = [0.0, 4.0, 8.0, 12.0];
for (let i = 0; i < torchYs.length; i++) {
  const y = torchYs[i];
  for (const side of [-1, 1]) {
    const tx = side * 3.92;
    const tz = 2.38;
    addCube('Bracket_' + i + '_' + side, [side * 4.28, y, tz - 0.16], [0.34, 0.07, 0.07], iron, 0.02, [0, 0, 0], 0);
    addCyl('Bowl_' + i + '_' + side, [tx, y, tz], 0.23, 0.18, 10, iron, [0, 0, 0]);
    addSphere('Coals_' + i + '_' + side, [tx, y, tz + 0.10], 0.16, emberMat, [1, 1, 0.35]);
    const f1 = addSphere('FlameA_' + i + '_' + side, [tx + rr(-0.04, 0.04), y + rr(-0.04, 0.04), tz + 0.34], 0.17, flame, [1.0, 0.95, 1.45]);
    const f2 = addSphere('FlameB_' + i + '_' + side, [tx + rr(-0.06, 0.06), y + rr(-0.05, 0.05), tz + 0.54], 0.10, flame, [0.9, 0.85, 1.65]);
    const f3 = addSphere('FlameC_' + i + '_' + side, [tx + rr(-0.04, 0.04), y + rr(-0.04, 0.04), tz + 0.70], 0.055, flame, [0.8, 0.8, 1.8]);
    addLight('TorchLight_' + i + '_' + side, [tx - side * 0.25, y, tz + 0.42], [1.0, 0.40, 0.13], 150, 0.16);
  }
}

addLight('PortalLight', [0.0, 14.6, 3.0], [1.0, 0.42, 0.14], 230, 0.8);
addLight('PortalFill', [0.0, 13.2, 2.2], [1.0, 0.36, 0.12], 70, 0.5);
addArea('MoonShaftMid', [0.0, 4.5, 8.8], [0.0, 0.0, 0.0], [0.30, 0.47, 0.78], 620, 3.6);
addArea('MoonShaftFar', [0.0, 11.0, 8.8], [0.0, 0.0, 0.0], [0.28, 0.45, 0.75], 380, 3.0);
addArea('MoonShaftNear', [0.0, -4.0, 8.8], [0.0, 0.0, 0.0], [0.26, 0.41, 0.68], 260, 3.2);

for (const side of [-1, 1]) {
  for (const cy of [7.0, 11.0]) {
    const baseX = side * 2.75;
    const baseZ = 8.7;
    for (let l = 0; l < 9; l++) {
      const rot = l % 2 === 0 ? [Math.PI / 2, 0, 0] : [Math.PI / 2, 0, Math.PI / 2];
      addTorus('Chain_' + side + '_' + cy + '_' + l, [baseX + rr(-0.02, 0.02), cy, baseZ - l * 0.26], 0.115, 0.030, rot, iron);
    }
  }
}

const rx = 0.0;
const ry = 0.8;
addTorus('RuneRingA', [rx, ry, 0.035], 1.18, 0.018, [0, 0, 0], runeMat);
addTorus('RuneRingB', [rx, ry, 0.036], 0.96, 0.014, [0, 0, 0], runeMat);
for (let k = 0; k < 12; k++) {
  const a = k / 12 * Math.PI * 2;
  const rad = k % 3 === 0 ? 1.07 : 1.07;
  if (k % 3 === 0) {
    addCube('RuneMark_' + k, [rx + Math.cos(a) * rad, ry + Math.sin(a) * rad, 0.04], [0.055, 0.018, 0.008], runeMat, 0, [0, 0, a + Math.PI / 2], 0);
  } else {
    addCube('RuneTick_' + k, [rx + Math.cos(a) * rad, ry + Math.sin(a) * rad, 0.04], [0.022, 0.022, 0.008], runeMat, 0, [0, 0, a], 0);
  }
}

for (let i = 0; i < 26; i++) {
  const side = rnd() < 0.5 ? -1 : 1;
  const x = side * rr(3.2, 5.3);
  const y = rr(-3.5, 13.5);
  const s = rr(0.08, 0.30);
  const rock = addSphere('Rubble_' + i, [x, y, s * 0.45], s, stoneDark, [rr(0.8, 1.5), rr(0.7, 1.3), rr(0.5, 0.9)]);
  rock.rotation_euler = [rr(0, 3.1), rr(0, 3.1), rr(0, 3.1)];
}

const world = D.worlds.new('DungeonWorld');
scene.world = world;
world.use_nodes = true;
const wnt = world.node_tree;
wnt.nodes.clear();
const wout = wnt.nodes.new('ShaderNodeOutputWorld');
const wbg = wnt.nodes.new('ShaderNodeBackground');
wbg.inputs.get('Color').default_value = [0.004, 0.007, 0.012, 1];
wbg.inputs.get('Strength').default_value = 0.22;
const wvol = wnt.nodes.new('ShaderNodeVolumeScatter');
wvol.inputs.get('Color').default_value = [0.52, 0.60, 0.74, 1];
wvol.inputs.get('Density').default_value = 0.014;
wvol.inputs.get('Anisotropy').default_value = 0.45;
wnt.links.new(wbg.outputs.get('Background'), wout.inputs.get('Surface'));
wnt.links.new(wvol.outputs.get('Volume'), wout.inputs.get('Volume'));

const camData = D.cameras.new('DungeonCam');
const cam = D.objects.new('DungeonCam', camData);
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [0.0, -9.2, 1.68];
const target = [0.0, 9.0, 2.65];
const dir = new Vector(target).sub(cam.location).normalize();
cam.rotation_euler = dir.to_track_quat('-Z', 'Y').to_euler();
camData.lens = 23.0;
camData.sensor_width = 36.0;

const comp = D.node_groups.new('DungeonComp', 'CompositorNodeTree');
comp.interface.new_socket({name: 'Image', in_out: 'OUTPUT', socket_type: 'NodeSocketColor'});
scene.compositing_node_group = comp;
scene.render.use_compositing = true;
const rl = comp.nodes.new('CompositorNodeRLayers');
const glare = comp.nodes.new('CompositorNodeGlare');
glare.inputs.get('Type').default_value = 'Bloom';
glare.inputs.get('Threshold').default_value = 1.8;
glare.inputs.get('Strength').default_value = 0.28;
glare.inputs.get('Size').default_value = 0.5;
const cout = comp.nodes.new('NodeGroupOutput');
comp.links.new(rl.outputs.get('Image'), glare.inputs.get('Image'));
comp.links.new(glare.outputs.get('Image'), cout.inputs.get('Image'));

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_wallpaper.blend'});
return {objects: D.objects.length, camera: scene.camera.name};
