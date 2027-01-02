const scene = C.scene;
scene.render.engine = 'CYCLES';
scene.cycles.samples = 128;
scene.cycles.use_denoising = true;
scene.cycles.device = 'GPU';
scene.render.resolution_x = 3440;
scene.render.resolution_y = 1440;
scene.render.resolution_percentage = 100;
scene.render.image_settings.file_format = 'PNG';
scene.render.film_transparent = false;
scene.view_settings.look = 'AgX - Medium High Contrast';
scene.view_settings.exposure = -0.30;

let seed = 4242;
function rnd() { seed = (seed * 1664525 + 1013904223) >>> 0; return seed / 4294967296; }
function rr(a, b) { return a + rnd() * (b - a); }

function stoneMat(name, tint, rough, bump, scale) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = rough;
  bsdf.inputs.get('Specular IOR Level').default_value = 0.42;
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const big = nt.nodes.new('ShaderNodeTexNoise');
  big.noise_dimensions = '3D';
  big.inputs.get('Scale').default_value = scale;
  big.inputs.get('Detail').default_value = 10.0;
  big.inputs.get('Roughness').default_value = 0.66;
  nt.links.new(c1.outputs.get('Object'), big.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.30;
  ramp.color_ramp.elements[0].color = [tint[0] * 0.24, tint[1] * 0.23, tint[2] * 0.22, 1];
  ramp.color_ramp.elements[1].position = 0.76;
  ramp.color_ramp.elements[1].color = [tint[0], tint[1], tint[2], 1];
  nt.links.new(big.outputs.get('Fac'), ramp.inputs.get('Fac'));
  const vor = nt.nodes.new('ShaderNodeTexVoronoi');
  vor.feature = 'DISTANCE_TO_EDGE';
  vor.inputs.get('Scale').default_value = scale * 0.8;
  const c2 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c2.outputs.get('Object'), vor.inputs.get('Vector'));
  const vramp = nt.nodes.new('ShaderNodeValToRGB');
  vramp.color_ramp.elements[0].position = 0.004;
  vramp.color_ramp.elements[0].color = [0.015, 0.014, 0.013, 1];
  vramp.color_ramp.elements[1].position = 0.09;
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
  fine.inputs.get('Scale').default_value = scale * 5.5;
  fine.inputs.get('Detail').default_value = 7.0;
  fine.inputs.get('Roughness').default_value = 0.72;
  const c3 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c3.outputs.get('Object'), fine.inputs.get('Vector'));
  const bumpNode = nt.nodes.new('ShaderNodeBump');
  bumpNode.inputs.get('Strength').default_value = bump;
  bumpNode.inputs.get('Distance').default_value = 0.07;
  nt.links.new(fine.outputs.get('Fac'), bumpNode.inputs.get('Height'));
  nt.links.new(bumpNode.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function boneMat(name, tint, rough, scale) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = rough;
  bsdf.inputs.get('Specular IOR Level').default_value = 0.35;
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.noise_dimensions = '3D';
  n.inputs.get('Scale').default_value = scale;
  n.inputs.get('Detail').default_value = 9.0;
  n.inputs.get('Roughness').default_value = 0.68;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.28;
  ramp.color_ramp.elements[0].color = [tint[0] * 0.22, tint[1] * 0.21, tint[2] * 0.19, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [tint[0], tint[1], tint[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  const m2 = nt.nodes.new('ShaderNodeMix');
  m2.data_type = 'RGBA';
  m2.blend_type = 'MULTIPLY';
  m2.inputs.get('Factor').default_value = 0.18;
  m2.inputs.get('B').default_value = [0.16, 0.13, 0.10, 1];
  nt.links.new(ramp.outputs.get('Color'), m2.inputs.get('A'));
  nt.links.new(m2.outputs.get('Result'), bsdf.inputs.get('Base Color'));
  const f = nt.nodes.new('ShaderNodeTexNoise');
  f.inputs.get('Scale').default_value = scale * 6.0;
  f.inputs.get('Detail').default_value = 6.0;
  const c2 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c2.outputs.get('Object'), f.inputs.get('Vector'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.6;
  b.inputs.get('Distance').default_value = 0.06;
  nt.links.new(f.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function metalMat(name, tint, rough, bump) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [tint[0], tint[1], tint[2], 1];
  bsdf.inputs.get('Metallic').default_value = 0.94;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 22.0;
  n.inputs.get('Detail').default_value = 7.0;
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.035;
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
  bsdf.inputs.get('Base Color').default_value = [0.01, 0.006, 0.005, 1];
  bsdf.inputs.get('Roughness').default_value = 0.65;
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
  bsdf.inputs.get('Base Color').default_value = [0.02, 0.008, 0.0, 1];
  bsdf.inputs.get('Roughness').default_value = 0.8;
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.noise_dimensions = '3D';
  n.inputs.get('Scale').default_value = 6.0;
  n.inputs.get('Detail').default_value = 4.0;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [0.50, 0.035, 0.004, 1];
  ramp.color_ramp.elements[1].position = 0.74;
  ramp.color_ramp.elements[1].color = [1.0, 0.30, 0.045, 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Emission Color'));
  bsdf.inputs.get('Emission Strength').default_value = 3.1;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function clothMat(name, col) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = 0.94;
  bsdf.inputs.get('Specular IOR Level').default_value = 0.12;
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 4.5;
  n.inputs.get('Detail').default_value = 8.0;
  n.inputs.get('Roughness').default_value = 0.72;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.28;
  ramp.color_ramp.elements[0].color = [col[0]*0.22, col[1]*0.20, col[2]*0.20, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [col[0], col[1], col[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const f = nt.nodes.new('ShaderNodeTexNoise');
  f.inputs.get('Scale').default_value = 32.0;
  f.inputs.get('Detail').default_value = 4.0;
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.4;
  b.inputs.get('Distance').default_value = 0.04;
  nt.links.new(f.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function barkMat(name) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = 0.92;
  bsdf.inputs.get('Base Color').default_value = [0.018, 0.015, 0.013, 1];
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 12.0;
  n.inputs.get('Detail').default_value = 8.0;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [0.008, 0.007, 0.006, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [0.055, 0.043, 0.034, 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.8;
  b.inputs.get('Distance').default_value = 0.05;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

const stone = stoneMat('GateStone', [0.135, 0.132, 0.125], 0.85, 0.70, 2.1);
const stoneDark = stoneMat('GateStoneDark', [0.070, 0.074, 0.074], 0.83, 0.60, 1.8);
const floorMat = stoneMat('GateFloor', [0.082, 0.086, 0.085], 0.27, 0.55, 3.0);
const skullStone = boneMat('SkullStone', [0.46, 0.41, 0.32], 0.68, 2.5);
const bone = boneMat('OldBone', [0.47, 0.42, 0.32], 0.72, 4.5);
const iron = metalMat('ForgedIron', [0.065, 0.060, 0.056], 0.42, 0.30);
const steel = metalMat('WornSteel', [0.20, 0.19, 0.17], 0.34, 0.20);
const voidMat = glowMat('VoidBlack', [0.0, 0.0, 0.0], 0.0);
const bloodGlow = glowMat('BloodGlow', [1.0, 0.06, 0.012], 1.25);
const eyeGlow = glowMat('EmberEye', [1.0, 0.075, 0.01], 10.0);
const haloGlow = glowMat('HaloRune', [1.0, 0.06, 0.012], 2.4);
const chestGlow = glowMat('ChestRune', [1.0, 0.045, 0.01], 0.55);
const flame = flameMat('BrazierFlame');
const candleWax = boneMat('CandleWax', [0.38, 0.34, 0.25], 0.55, 9.0);
const cloth = clothMat('CrimsonCloth', [0.115, 0.02, 0.018]);
const bark = barkMat('DeadRoots');

function assign(ob, mat) { ob.data.materials.append(mat); return ob; }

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
    tex.noise_scale = 0.6;
    tex.noise_depth = 2;
    const dm = ob.modifiers.new('Displace', 'DISPLACE');
    dm.texture = tex;
    dm.strength = disp;
    dm.texture_coords = 'GLOBAL';
  }
  if (mat) assign(ob, mat);
  return ob;
}

function addCyl(name, loc, radius, depth, verts, mat, rot, smooth) {
  bpy.ops.mesh.primitive_cylinder_add({vertices: verts, radius: radius, depth: depth, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  if (smooth) ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}

function addCone(name, loc, r1, r2, depth, mat, rot, verts, smooth) {
  bpy.ops.mesh.primitive_cone_add({vertices: verts || 16, radius1: r1, radius2: r2, depth: depth, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  if (smooth) ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}

function addSphere(name, loc, radius, mat, scale, rot, smooth, subdiv) {
  if (subdiv === 'uv') {
    bpy.ops.mesh.primitive_uv_sphere_add({segments: 40, ring_count: 20, radius: radius, location: loc});
  } else {
    bpy.ops.mesh.primitive_ico_sphere_add({subdivisions: 2, radius: radius, location: loc});
  }
  const ob = C.active_object;
  ob.name = name;
  if (scale) ob.scale = scale;
  if (rot) ob.rotation_euler = rot;
  if (smooth) ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}

function addTorus(name, loc, major, minor, rot, mat) {
  bpy.ops.mesh.primitive_torus_add({major_radius: major, minor_radius: minor, major_segments: 32, minor_segments: 10, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}

function addBetween(name, p1, p2, r1, r2, mat, verts) {
  const v1 = new Vector(p1);
  const v2 = new Vector(p2);
  const d = v2.sub(v1);
  const len = d.length;
  if (len < 0.0001) return null;
  const dir = d.div(len);
  const rot = dir.to_track_quat('Z', 'Y').to_euler();
  const mid = v1.add(v2).mul(0.5);
  const ob = addCone(name, [mid.x, mid.y, mid.z], r1, r2, len, mat, [rot.x, rot.y, rot.z], verts || 10, true);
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

function addArea(name, loc, rot, color, energy, size) {
  bpy.ops.object.light_add({type: 'AREA', location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  ob.data.size = size;
  return ob;
}

for (let ix = 0; ix < 10; ix++) {
  for (let iy = 0; iy < 15; iy++) {
    const x = -7.65 + ix * 1.7 + rr(-0.025, 0.025);
    const y = -8.5 + iy * 1.7 + rr(-0.025, 0.025);
    const hz = rr(0.11, 0.16);
    addCube('Slab_' + ix + '_' + iy, [x, y, -hz + rr(-0.015, 0.01)], [0.79, 0.80, hz], floorMat, 0.035, [0, 0, rr(-0.014, 0.014)], 0.02);
  }
}

addCube('Step1', [0, 7.45, 0.07], [4.4, 0.85, 0.08], stoneDark, 0.03, [0, 0, 0], 0.02);
addCube('Step2', [0, 8.85, 0.14], [4.1, 0.85, 0.11], stoneDark, 0.03, [0, 0, 0], 0.02);

addCube('LeftRearWall', [-7.8, 2.0, 5.4], [1.1, 13.0, 5.6], stoneDark, 0.05, [0, 0, 0], 0.06);
addCube('RightRearWall', [7.8, 2.0, 5.4], [1.1, 13.0, 5.6], stoneDark, 0.05, [0, 0, 0], 0.06);
addCube('VaultCeiling', [0, 2.0, 10.95], [8.5, 13.0, 0.35], stoneDark, 0.05, [0, 0, 0], 0.08);

addCube('GateWallLeft', [-4.0, 10.6, 5.4], [2.5, 0.55, 5.4], stoneDark, 0.06, [0, 0, 0], 0.06);
addCube('GateWallRight', [4.0, 10.6, 5.4], [2.5, 0.55, 5.4], stoneDark, 0.06, [0, 0, 0], 0.06);
addCube('GateWallTop', [0, 10.6, 8.75], [1.55, 0.55, 1.85], stoneDark, 0.06, [0, 0, 0], 0.06);
addCube('GateLintel', [0, 10.25, 4.78], [2.15, 0.55, 0.34], stone, 0.05, [0, 0, 0], 0.04);
for (const side of [-1, 1]) {
  addCube('GateJamb_' + side, [side * 1.78, 10.2, 2.55], [0.34, 0.62, 2.55], stone, 0.05, [0, 0, 0], 0.04);
  addCube('GateJambBand_' + side, [side * 1.78, 10.15, 1.1], [0.42, 0.66, 0.14], stoneDark, 0.03, [0, 0, 0], 0.03);
  addCube('GateJambBand2_' + side, [side * 1.78, 10.15, 3.9], [0.42, 0.66, 0.14], stoneDark, 0.03, [0, 0, 0], 0.03);
}
const archR = 1.82;
for (let k = 0; k < 11; k++) {
  const th = (k + 0.5) / 11 * Math.PI;
  const x = archR * Math.cos(th);
  const z = 5.05 + archR * Math.sin(th) * 0.78;
  addCube('GateArch_' + k, [x, 10.1, z], [0.40, 0.56, 0.21], stone, 0.04, [0, Math.PI / 2 - th, 0], 0.035);
}

addCube('PortalGlowPlane', [0, 12.6, 2.7], [2.6, 0.12, 3.0], bloodGlow, 0, [0, 0, 0], 0);
for (let k = 0; k < 8; k++) {
  addCyl('Portcullis_' + k, [-1.4 + k * 0.4, 10.72, 2.55], 0.055, 4.8, 8, iron, [0, 0, 0], true);
}
for (const bz of [0.65, 1.75, 2.85, 3.85, 4.45]) {
  addCyl('PortcullisBar_' + bz, [0, 10.72, bz], 0.062, 3.4, 8, iron, [0, Math.PI / 2, 0], true);
}
for (const bx of [-0.95, 0.95]) {
  addTorus('GateRing_' + bx, [bx, 10.62, 2.55], 0.32, 0.055, [0, 0, 0], iron);
}

for (const side of [-1, 1]) {
  const ban = addCube('GateBanner_' + side, [side * 3.25, 9.92, 5.15], [0.52, 0.035, 1.65], cloth, 0.01, [0, 0, 0], 0.16);
  const tail = addCube('GateBannerTail_' + side, [side * 3.25 + 0.18, 9.93, 3.65], [0.27, 0.03, 0.7], cloth, 0.008, [0, 0, 0], 0.16);
  addCyl('GateBannerRod_' + side, [side * 3.25, 9.88, 6.88], 0.045, 1.3, 8, iron, [0, 0, Math.PI / 2], true);
}

const haloY = 10.28;
const haloZ = 6.72;
addTorus('SkullHalo', [0, haloY, haloZ], 2.72, 0.13, [Math.PI / 2, 0, 0], iron);
addTorus('SkullHaloInner', [0, haloY - 0.02, haloZ], 2.32, 0.045, [Math.PI / 2, 0, 0], iron);
for (let k = 0; k < 16; k++) {
  const a = k / 16 * Math.PI * 2;
  const r = 2.55;
  const isRune = k % 2 === 0;
  addCube('HaloMark_' + k, [Math.cos(a) * r, haloY - 0.10, haloZ + Math.sin(a) * r], [isRune ? 0.085 : 0.04, 0.035, isRune ? 0.23 : 0.11], isRune ? haloGlow : iron, 0.008, [0, -a, 0], 0);
}
for (let k = 0; k < 8; k++) {
  const a = (k + 0.5) / 8 * Math.PI * 2;
  addCone('HaloSpike_' + k, [Math.cos(a) * 3.05, haloY, haloZ + Math.sin(a) * 3.05], 0.13, 0.0, 0.55, iron, [0, Math.PI / 2 - a, 0], 6, false);
}

const SX = 0.0;
const SY = 9.35;
const SZ = 6.72;

addSphere('SkullCranium', [SX, SY + 0.15, SZ], 1.0, skullStone, [1.52, 1.12, 1.26], [0, 0, 0], true, 'uv');
addSphere('SkullBack', [SX, SY + 0.45, SZ + 0.1], 1.0, skullStone, [1.35, 0.95, 1.05], [0, 0, 0], true, 'uv');
for (const side of [-1, 1]) {
  addSphere('SkullBrow_' + side, [side * 0.60, SY - 0.30, SZ + 0.16], 1.0, skullStone, [0.70, 0.36, 0.23], [0, -side * 0.34, 0], true, 'uv');
  addSphere('SkullSocket_' + side, [side * 0.56, SY - 0.42, SZ - 0.12], 1.0, voidMat, [0.43, 0.25, 0.35], [0, 0, side * 0.12], true, 'uv');
  addSphere('SkullEye_' + side, [side * 0.54, SY - 0.58, SZ - 0.10], 0.095, eyeGlow, [1.0, 0.48, 0.78], [0, 0, 0], false);
  addSphere('SkullCheek_' + side, [side * 0.97, SY - 0.10, SZ - 0.62], 1.0, skullStone, [0.36, 0.42, 0.56], [0, 0, side * 0.25], true, 'uv');
  addSphere('SkullTemple_' + side, [side * 1.18, SY + 0.05, SZ + 0.10], 1.0, skullStone, [0.42, 0.55, 0.60], [0, 0, 0], true, 'uv');
  addSphere('SkullSocketGlint_' + side, [side * 0.55, SY - 0.56, SZ - 0.10], 0.28, glowMat('EyeHalo' + side, [1.0, 0.03, 0.006], 0.45), [0.95, 0.26, 0.8], [0, 0, 0], true, 'uv');
}
addSphere('SkullNasalL', [-0.10, SY - 0.42, SZ - 0.55], 1.0, voidMat, [0.11, 0.18, 0.24], [0, 0, 0.35], true, 'uv');
addSphere('SkullNasalR', [0.10, SY - 0.42, SZ - 0.55], 1.0, voidMat, [0.11, 0.18, 0.24], [0, 0, -0.35], true, 'uv');
addSphere('SkullMuzzle', [SX, SY - 0.12, SZ - 0.92], 1.0, skullStone, [0.82, 0.56, 0.50], [0, 0, 0], true, 'uv');
addSphere('SkullMouthVoid', [SX, SY - 0.32, SZ - 1.35], 1.0, voidMat, [0.74, 0.30, 0.34], [0, 0, 0], true, 'uv');
addSphere('SkullMouthGlow', [SX, SY - 0.25, SZ - 1.42], 1.0, glowMat('MouthEmber', [1.0, 0.08, 0.015], 1.8), [0.48, 0.16, 0.22], [0, 0, 0], true, 'uv');

for (let k = 0; k < 11; k++) {
  const u = (k - 5) / 5;
  const tx = SX + u * 0.72;
  const edge = 1.0 - u * u * 0.35;
  const tz = SZ - 1.19 - 0.04 * (1.0 - Math.abs(u)) + (Math.abs(u) > 0.88 ? 0.06 : 0.0);
  const len = k === 0 || k === 10 ? 0.52 : (0.20 + 0.10 * edge);
  const rad = k === 0 || k === 10 ? 0.095 : 0.058;
  addCone('SkullToothU_' + k, [tx, SY - 0.47, tz - len * 0.35], 0.0, rad, len, bone, [0, 0, 0], 8, true);
}
for (let k = 0; k < 10; k++) {
  const u = (k - 4.5) / 4.5;
  const tx = SX + u * 0.62;
  const tz = SZ - 2.06 + 0.04 * Math.abs(u);
  const len = k === 0 || k === 9 ? 0.40 : (0.16 + 0.05 * (1 - Math.abs(u)));
  const rad = k === 0 || k === 9 ? 0.08 : 0.05;
  addCone('SkullToothL_' + k, [tx, SY - 0.46, tz + len * 0.30], rad, 0.0, len, bone, [0, 0, 0], 8, true);
}
addSphere('SkullMandible', [SX, SY - 0.25, SZ - 1.86], 1.0, skullStone, [0.80, 0.44, 0.24], [0, 0, 0], true, 'uv');
for (const side of [-1, 1]) {
  addSphere('SkullRamus_' + side, [side * 0.67, SY + 0.12, SZ - 1.60], 1.0, skullStone, [0.22, 0.28, 0.52], [0, 0, side * 0.22], true, 'uv');
}

function hornCurve(side, t) {
  const p0 = [0.95, 8.95, 7.08];
  const p1 = [2.25, 9.15, 7.25];
  const p2 = [2.45, 8.95, 8.65];
  const p3 = [1.48, 8.72, 9.62];
  const u = 1.0 - t;
  const x = u*u*u*p0[0] + 3*u*u*t*p1[0] + 3*u*t*t*p2[0] + t*t*t*p3[0];
  const y = u*u*u*p0[1] + 3*u*u*t*p1[1] + 3*u*t*t*p2[1] + t*t*t*p3[1];
  const z = u*u*u*p0[2] + 3*u*u*t*p1[2] + 3*u*t*t*p2[2] + t*t*t*p3[2];
  return [side * x, y, z];
}
for (const side of [-1, 1]) {
  for (let k = 0; k < 14; k++) {
    const t0 = k / 14;
    const t1 = (k + 1) / 14;
    const a = hornCurve(side, t0);
    const b = hornCurve(side, t1);
    const r0 = 0.36 * Math.pow(1.0 - t0, 0.82) + 0.025;
    const r1 = 0.36 * Math.pow(1.0 - t1, 0.82) + 0.025;
    addBetween('Horn_' + side + '_' + k, a, b, r0, r1, skullStone, 12);
  }
  addSphere('HornBase_' + side, [side * 1.07, 8.98, 7.03], 1.0, skullStone, [0.44, 0.42, 0.44], [0, 0, 0], true, 'uv');
}

function addSkull(name, x, y, z, sc, yaw) {
  addSphere(name + '_C', [x, y, z + 0.18 * sc], 0.15 * sc, bone, [1.05, 1.05, 0.95], [0, 0, yaw], true, 'uv');
  addCube(name + '_J', [x - Math.sin(yaw) * 0.045 * sc, y + Math.cos(yaw) * 0.045 * sc, z + 0.055 * sc], [0.075 * sc, 0.052 * sc, 0.045 * sc], bone, 0.014, [0, 0, yaw], 0);
  const ex = Math.sin(yaw) * 0.075 * sc;
  const ey = -Math.cos(yaw) * 0.075 * sc;
  addSphere(name + '_EL', [x + ex + Math.cos(yaw) * 0.05 * sc, y + ey + Math.sin(yaw) * 0.05 * sc, z + 0.21 * sc], 0.034 * sc, voidMat, [1.0, 0.8, 1.0], [0, 0, 0], true, 'uv');
  addSphere(name + '_ER', [x + ex - Math.cos(yaw) * 0.05 * sc, y + ey - Math.sin(yaw) * 0.05 * sc, z + 0.21 * sc], 0.034 * sc, voidMat, [1.0, 0.8, 1.0], [0, 0, 0], true, 'uv');
}

let skullN = 0;
const piles = [
  [-4.9, -3.2, 7, 1.0], [-3.5, -1.0, 4, 0.9], [4.8, -2.6, 8, 1.0], [3.7, 0.4, 4, 0.95],
  [-2.9, 6.2, 4, 0.9], [3.1, 6.7, 4, 0.9], [-5.6, 3.0, 4, 0.95], [5.7, 3.3, 4, 0.95],
  [-1.7, 8.3, 3, 0.85], [1.6, 8.4, 3, 0.85]
];
for (const [px, py, cnt, sc0] of piles) {
  for (let i = 0; i < cnt; i++) {
    const sx = px + rr(-0.55, 0.55) * sc0;
    const sy = py + rr(-0.50, 0.50) * sc0;
    const z = rr(0.0, 0.18) + (i > 1 ? rr(0.08, 0.22) : 0.0);
    addSkull('Skull_' + skullN, sx, sy, z, sc0 * rr(0.85, 1.25), rr(0, 6.28));
    skullN++;
  }
}
for (let i = 0; i < 22; i++) {
  const side = i % 2 === 0 ? -1 : 1;
  const x = side * rr(2.2, 6.6);
  const y = rr(-5.5, 8.5);
  const z = rr(0.05, 0.15);
  const len = rr(0.35, 0.75);
  const a = rr(0, 3.14);
  addCyl('BoneShard_' + i, [x, y, z], rr(0.025, 0.04), len, 7, bone, [rr(0, 3.1), 0, a], true);
}

function addSentinel(name, sx, sy, sc, yaw) {
  addCube(name + '_Plinth', [sx, sy, 0.18 * sc], [1.0 * sc, 0.95 * sc, 0.18 * sc], stoneDark, 0.04, [0, 0, yaw], 0.03);
  addCube(name + '_Plinth2', [sx, sy, 0.40 * sc], [0.86 * sc, 0.82 * sc, 0.08 * sc], stone, 0.03, [0, 0, yaw], 0.02);
  addCone(name + '_Robe', [sx, sy + 0.03 * sc, 2.05 * sc], 1.02 * sc, 0.50 * sc, 3.25 * sc, stone, [0, 0, yaw], 22, true).scale = [1.0, 0.82, 1.0];
  addSphere(name + '_Chest', [sx, sy + 0.04 * sc, 3.55 * sc], 0.72 * sc, stone, [1.0, 0.68, 0.86], [0, 0, yaw], true, 'uv');
  for (const side of [-1, 1]) {
    addSphere(name + '_Shoulder_' + side, [sx + side * 0.62 * sc, sy + 0.02 * sc, 3.78 * sc], 0.40 * sc, stone, [1.05, 0.95, 0.78], [0, 0, yaw], true, 'uv');
    addSphere(name + '_Pauldron_' + side, [sx + side * 0.74 * sc, sy - 0.02 * sc, 3.92 * sc], 0.30 * sc, stoneDark, [1.05, 1.0, 0.72], [0, 0, yaw], true, 'uv');
  }
  addSphere(name + '_Hood', [sx, sy, 4.52 * sc], 0.46 * sc, stoneDark, [0.95, 0.95, 1.14], [0, 0, yaw], true, 'uv');
  addSphere(name + '_HoodBack', [sx, sy + 0.13 * sc, 4.72 * sc], 0.40 * sc, stoneDark, [0.92, 0.80, 1.02], [0.18, 0, yaw], true, 'uv');
  addCone(name + '_HoodPeak', [sx, sy + 0.10 * sc, 5.20 * sc], 0.30 * sc, 0.015 * sc, 0.82 * sc, stoneDark, [-0.16, 0, yaw], 16, true);
  addSphere(name + '_Face', [sx, sy - 0.36 * sc, 4.58 * sc], 1.0, voidMat, [0.23 * sc, 0.16 * sc, 0.34 * sc], [0, 0, yaw], true, 'uv');
  for (const side of [-1, 1]) {
    addSphere(name + '_Eye_' + side, [sx + side * 0.095 * sc, sy - 0.535 * sc, 4.64 * sc], 0.045 * sc, eyeGlow, [1.0, 0.65, 1.0], [0, 0, 0], false);
  }
  addCube(name + '_ChestRune', [sx, sy - 0.40 * sc, 3.48 * sc], [0.06 * sc, 0.024 * sc, 0.11 * sc], chestGlow, 0.008, [0, 0, 0.785], 0);
  for (const side of [-1, 1]) {
    const sh = [sx + side * 0.58 * sc, sy - 0.05 * sc, 3.62 * sc];
    const el = [sx + side * 0.42 * sc, sy - 0.42 * sc, 3.18 * sc];
    const hd = [sx, sy - 0.66 * sc, 3.05 * sc];
    addBetween(name + '_UpArm_' + side, sh, el, 0.27 * sc, 0.20 * sc, stone, 12);
    addBetween(name + '_ForeArm_' + side, el, hd, 0.21 * sc, 0.15 * sc, stoneDark, 12);
    addSphere(name + '_Hand_' + side, hd, 0.14 * sc, stoneDark, [1.0, 1.0, 0.9], [0, 0, 0], true, 'uv');
  }
  addCube(name + '_Blade', [sx, sy - 0.72 * sc, 2.12 * sc], [0.085 * sc, 0.032 * sc, 1.02 * sc], steel, 0.012, [0, 0, 0], 0);
  addCone(name + '_BladeTip', [sx, sy - 0.72 * sc, 0.94 * sc], 0.0, 0.085 * sc, 0.35 * sc, steel, [0, 0, 0], 4, false);
  addCube(name + '_Guard', [sx, sy - 0.72 * sc, 3.15 * sc], [0.36 * sc, 0.075 * sc, 0.075 * sc], iron, 0.015, [0, 0, 0], 0);
  addCyl(name + '_Grip', [sx, sy - 0.72 * sc, 3.38 * sc], 0.055 * sc, 0.38 * sc, 8, iron, [0, 0, 0], true);
  addSphere(name + '_Pommel', [sx, sy - 0.72 * sc, 3.60 * sc], 0.11 * sc, iron, [1, 1, 1], [0, 0, 0], true, 'uv');
}
addSentinel('SentinelL', -3.95, 1.75, 0.97, 0.16);
addSentinel('SentinelR', 3.95, 1.75, 0.97, -0.16);
addLight('HoodLightL', [-3.95, 1.16, 4.52], [1.0, 0.07, 0.015], 16, 0.10);
addLight('HoodLightR', [3.95, 1.16, 4.52], [1.0, 0.07, 0.015], 16, 0.10);

function addBrazier(name, x, y, z, sc) {
  addCyl(name + '_Post', [x, y, z - 0.55 * sc], 0.10 * sc, 1.1 * sc, 10, iron, [0, 0, 0], true);
  addCone(name + '_Foot', [x, y, z - 1.08 * sc], 0.42 * sc, 0.10 * sc, 0.22 * sc, iron, [0, 0, 0], 12, true);
  addCone(name + '_Bowl', [x, y, z + 0.08 * sc], 0.24 * sc, 0.56 * sc, 0.34 * sc, iron, [0, 0, 0], 16, true);
  addTorus(name + '_Rim', [x, y, z + 0.25 * sc], 0.56 * sc, 0.055 * sc, [0, 0, 0], iron);
  addSphere(name + '_Coals', [x, y, z + 0.27 * sc], 0.40 * sc, glowMat(name + '_CoalGlow', [1.0, 0.15, 0.025], 2.0), [1.0, 1.0, 0.30], [0, 0, 0], false);
  addSphere(name + '_FlameA', [x + rr(-0.06, 0.06), y + rr(-0.05, 0.05), z + 0.61 * sc], 0.24 * sc, flame, [0.85, 0.85, 1.65], [0, 0, 0], true, 'uv');
  addSphere(name + '_FlameB', [x + rr(-0.08, 0.08), y + rr(-0.07, 0.07), z + 0.92 * sc], 0.14 * sc, flame, [0.85, 0.8, 1.85], [0, 0, 0], true, 'uv');
  addSphere(name + '_FlameC', [x + rr(-0.05, 0.05), y + rr(-0.05, 0.05), z + 1.16 * sc], 0.075 * sc, flame, [0.8, 0.8, 2.0], [0, 0, 0], true, 'uv');
  addLight(name + '_Light', [x, y - 0.15, z + 0.75 * sc], [1.0, 0.25, 0.065], 150 * sc * sc, 0.22);
}
addBrazier('BrazierL', -4.85, 4.55, 1.55, 1.05);
addBrazier('BrazierR', 4.85, 4.55, 1.55, 1.05);

function addCage(name, cx, cy, cz, drop, sc, yaw) {
  for (let l = 0; l < Math.floor(drop / 0.28); l++) {
    const rot = l % 2 === 0 ? [Math.PI / 2, 0, 0] : [Math.PI / 2, 0, Math.PI / 2];
    addTorus(name + '_Chain_' + l, [cx + rr(-0.015, 0.015), cy, 10.55 - l * 0.28], 0.10, 0.027, rot, iron);
  }
  const r = 0.46 * sc;
  addTorus(name + '_Top', [cx, cy, cz + r * 0.95], r, 0.035 * sc, [0, 0, 0], iron);
  addTorus(name + '_Bot', [cx, cy, cz - r * 1.15], r, 0.04 * sc, [0, 0, 0], iron);
  addTorus(name + '_Mid', [cx, cy, cz], r, 0.026 * sc, [0, 0, 0], iron);
  for (let b = 0; b < 9; b++) {
    const a = b / 9 * Math.PI * 2 + 0.2;
    addCyl(name + '_Bar_' + b, [cx + Math.cos(a) * r, cy + Math.sin(a) * r, cz - r * 0.1], 0.026 * sc, r * 2.1, 6, iron, [0, 0, 0], false);
  }
  for (let b = 0; b < 5; b++) {
    const a = b / 5 * Math.PI * 2;
    addCyl(name + '_Dome_' + b, [cx + Math.cos(a) * r * 0.45, cy + Math.sin(a) * r * 0.45, cz + r * 1.25], 0.024 * sc, r * 0.9, 6, iron, [Math.sin(a) * 0.65, Math.cos(a) * 0.65, 0], false);
  }
  addCyl(name + '_Spine', [cx, cy, cz - 0.05 * sc], 0.042 * sc, r * 1.25, 8, bone, [0, 0, 0], true);
  for (let rb = 0; rb < 4; rb++) {
    addTorus(name + '_Rib_' + rb, [cx, cy, cz + (0.18 - rb * 0.12) * sc], (0.24 - rb * 0.02) * sc, 0.027 * sc, [Math.PI / 2, 0, 0.2], bone);
  }
  addSphere(name + '_Skull', [cx, cy + 0.02, cz + 0.40 * sc], 0.135 * sc, bone, [1.0, 1.05, 1.15], [0, 0, 0], true, 'uv');
}
addCage('CageLeft', -2.75, 6.2, 5.25, 3.15, 0.95, 0.2);
addCage('CageRight', 2.85, 7.4, 5.65, 2.45, 0.85, -0.2);

function addRoot(name, pts, r0, r1) {
  for (let i = 0; i < pts.length - 1; i++) {
    const t0 = i / (pts.length - 1);
    const t1 = (i + 1) / (pts.length - 1);
    const a = r0 + (r1 - r0) * t0;
    const b = r0 + (r1 - r0) * t1;
    addBetween(name + '_' + i, pts[i], pts[i + 1], a, b, bark, 8);
  }
}
addRoot('RootL1', [[-7.6,-6.0,0.15],[-6.5,-4.8,0.22],[-5.6,-4.0,0.18],[-4.6,-3.7,0.12],[-3.9,-3.2,0.05]], 0.16, 0.025);
addRoot('RootL2', [[-7.0,-4.4,0.2],[-6.1,-3.2,0.30],[-5.4,-2.1,0.22],[-4.8,-1.6,0.12],[-4.0,-1.4,0.04]], 0.13, 0.02);
addRoot('RootL3', [[-7.4,-2.5,0.16],[-6.6,-1.5,0.26],[-6.0,-0.2,0.34],[-5.9,1.0,0.50],[-5.7,2.1,0.85],[-5.5,2.8,1.3]], 0.15, 0.025);
addRoot('RootR1', [[7.6,-5.8,0.14],[6.6,-4.4,0.22],[5.8,-3.6,0.1],[4.9,-3.1,0.0]], 0.15, 0.025);
addRoot('RootR2', [[7.2,-4.0,0.18],[6.3,-2.8,0.30],[5.6,-1.8,0.18],[4.8,-1.5,0.04]], 0.12, 0.02);
addRoot('RootR3', [[7.4,-1.8,0.16],[6.8,-0.4,0.30],[6.3,1.0,0.55],[6.1,2.3,0.95]], 0.14, 0.025);

function addCandleCluster(name, cx, cy, sc) {
  for (let i = 0; i < 6; i++) {
    const x = cx + rr(-0.35, 0.35) * sc;
    const y = cy + rr(-0.28, 0.28) * sc;
    const h = rr(0.16, 0.42) * sc;
    addCyl(name + '_Wax_' + i, [x, y, h * 0.5], rr(0.028, 0.045) * sc, h, 8, candleWax, [0, 0, 0], true);
    addCone(name + '_Flame_' + i, [x, y, h + 0.055 * sc], 0.0, 0.035 * sc, 0.12 * sc, flame, [0, 0, 0], 8, true);
  }
  addLight(name + '_Light', [cx, cy, 0.55 * sc], [1.0, 0.33, 0.10], 28 * sc, 0.2);
}
addCandleCluster('CandlesL', -3.1, 3.6, 1.0);
addCandleCluster('CandlesR', 3.25, 4.0, 0.9);
addCandleCluster('CandlesStepL', -2.3, 6.85, 0.85);
addCandleCluster('CandlesStepR', 2.45, 6.65, 0.85);

for (const side of [-1, 1]) {
  addCube('NavePillar_' + side, [side * 6.1, 4.2, 5.4], [0.65, 0.65, 5.4], stoneDark, 0.10, [0, 0, 0], 0.07);
  addCube('NavePillarBase_' + side, [side * 6.1, 4.2, 0.42], [0.92, 0.92, 0.42], stone, 0.08, [0, 0, 0], 0.04);
  addCube('NavePillarCap_' + side, [side * 6.1, 4.2, 9.2], [0.92, 0.92, 0.38], stone, 0.08, [0, 0, 0], 0.04);
  for (let k = 0; k < 9; k++) {
    const th = (k + 0.5) / 9 * Math.PI * 0.66;
    const rr2 = 5.0;
    const ax = side * (6.1 - rr2 * Math.sin(th) * 0.55);
    const az = 8.65 + rr2 * Math.cos(th) * 0.55;
    addCube('NaveArch_' + side + '_' + k, [ax, 4.2, az], [0.55, 0.5, 0.26], stone, 0.05, [0, side * (th - 0.5), 0], 0.04);
  }
  addCube('BrokenColumn_' + side, [side * 7.05, -2.8, 1.9], [0.7, 0.7, 1.9], stoneDark, 0.09, [0, 0, rr(-0.1, 0.1)], 0.08);
  addCube('BrokenCap_' + side, [side * 7.1, -3.3, 0.45], [0.95, 0.85, 0.45], stone, 0.08, [0.25, 0.3, 0.4], 0.05);
}
addCube('Rubble1', [-5.7, -0.8, 0.45], [0.65, 0.55, 0.45], stoneDark, 0.08, [0.2, 0.4, 0.5], 0.06);
addCube('Rubble2', [5.9, -0.4, 0.35], [0.55, 0.75, 0.35], stoneDark, 0.07, [0.4, 0.1, 0.2], 0.06);
addCube('Rubble3', [4.8, 7.2, 0.32], [0.7, 0.5, 0.32], stoneDark, 0.06, [0.1, 0.5, 0.3], 0.05);

addLight('PortalLightLow', [0.0, 9.4, 2.3], [1.0, 0.075, 0.02], 380, 1.4);
addLight('PortalLightHigh', [0.0, 9.7, 4.4], [1.0, 0.09, 0.022], 190, 1.0);
addLight('SkullUnderRed', [0.0, 8.1, 5.05], [1.0, 0.09, 0.02], 150, 0.7);
addLight('SkullEyeL', [-0.54, 8.35, 6.60], [1.0, 0.08, 0.015], 28, 0.22);
addLight('SkullEyeR', [0.54, 8.35, 6.60], [1.0, 0.08, 0.015], 28, 0.22);
addLight('SkullRimCool', [0.0, 7.4, 9.0], [0.20, 0.36, 0.62], 380, 1.4);
addArea('MoonShaftTop', [0.0, 2.5, 10.3], [0, 0, 0], [0.15, 0.29, 0.50], 780, 4.2);
addArea('MoonShaftBack', [0.0, 8.0, 10.3], [0, 0, 0], [0.14, 0.26, 0.46], 380, 3.4);
addArea('MoonShaftFore', [-1.6, -3.2, 10.3], [0, 0, 0], [0.13, 0.24, 0.44], 520, 3.8);
addLight('ForegroundRimL', [-4.2, -1.6, 3.2], [0.18, 0.28, 0.46], 60, 0.8);
addLight('ForegroundRimR', [4.2, -1.4, 3.0], [0.18, 0.28, 0.46], 60, 0.8);

const world = D.worlds.new('GateWorld');
scene.world = world;
world.use_nodes = true;
const wnt = world.node_tree;
wnt.nodes.clear();
const wout = wnt.nodes.new('ShaderNodeOutputWorld');
const wbg = wnt.nodes.new('ShaderNodeBackground');
wbg.inputs.get('Color').default_value = [0.002, 0.003, 0.006, 1];
wbg.inputs.get('Strength').default_value = 0.15;
const wvol = wnt.nodes.new('ShaderNodeVolumeScatter');
wvol.inputs.get('Color').default_value = [0.26, 0.35, 0.44, 1];
wvol.inputs.get('Density').default_value = 0.017;
wvol.inputs.get('Anisotropy').default_value = 0.58;
wnt.links.new(wbg.outputs.get('Background'), wout.inputs.get('Surface'));
wnt.links.new(wvol.outputs.get('Volume'), wout.inputs.get('Volume'));

const camData = D.cameras.new('GateCam');
const cam = D.objects.new('GateCam', camData);
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [0.0, -7.4, 1.45];
const target = [0.0, 8.0, 4.55];
const dir = new Vector(target).sub(cam.location).normalize();
cam.rotation_euler = dir.to_track_quat('-Z', 'Y').to_euler();
camData.lens = 20.0;
camData.sensor_width = 36.0;

const comp = D.node_groups.new('GateComp', 'CompositorNodeTree');
comp.interface.new_socket({name: 'Image', in_out: 'OUTPUT', socket_type: 'NodeSocketColor'});
scene.compositing_node_group = comp;
scene.render.use_compositing = true;
const rl = comp.nodes.new('CompositorNodeRLayers');
const glare = comp.nodes.new('CompositorNodeGlare');
glare.inputs.get('Type').default_value = 'Bloom';
glare.inputs.get('Threshold').default_value = 1.5;
glare.inputs.get('Strength').default_value = 0.22;
glare.inputs.get('Size').default_value = 0.5;
const cout = comp.nodes.new('NodeGroupOutput');
comp.links.new(rl.outputs.get('Image'), glare.inputs.get('Image'));
comp.links.new(glare.outputs.get('Image'), cout.inputs.get('Image'));

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_gate.blend'});
return {objects: D.objects.length, camera: scene.camera.name};
