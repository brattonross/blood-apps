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
scene.view_settings.exposure = -0.45;

let seed = 7919;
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
  big.inputs.get('Roughness').default_value = 0.68;
  nt.links.new(c1.outputs.get('Object'), big.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.30;
  ramp.color_ramp.elements[0].color = [tint[0]*0.26, tint[1]*0.25, tint[2]*0.24, 1];
  ramp.color_ramp.elements[1].position = 0.76;
  ramp.color_ramp.elements[1].color = [tint[0], tint[1], tint[2], 1];
  nt.links.new(big.outputs.get('Fac'), ramp.inputs.get('Fac'));
  const vor = nt.nodes.new('ShaderNodeTexVoronoi');
  vor.feature = 'DISTANCE_TO_EDGE';
  vor.inputs.get('Scale').default_value = scale * 0.72;
  const c2 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c2.outputs.get('Object'), vor.inputs.get('Vector'));
  const vramp = nt.nodes.new('ShaderNodeValToRGB');
  vramp.color_ramp.elements[0].position = 0.004;
  vramp.color_ramp.elements[0].color = [0.012, 0.011, 0.010, 1];
  vramp.color_ramp.elements[1].position = 0.085;
  vramp.color_ramp.elements[1].color = [1, 1, 1, 1];
  nt.links.new(vor.outputs.get('Distance'), vramp.inputs.get('Fac'));
  const mix = nt.nodes.new('ShaderNodeMix');
  mix.data_type = 'RGBA';
  mix.blend_type = 'MULTIPLY';
  mix.inputs.get('Factor').default_value = 0.74;
  nt.links.new(ramp.outputs.get('Color'), mix.inputs.get('A'));
  nt.links.new(vramp.outputs.get('Color'), mix.inputs.get('B'));
  nt.links.new(mix.outputs.get('Result'), bsdf.inputs.get('Base Color'));
  const fine = nt.nodes.new('ShaderNodeTexNoise');
  fine.noise_dimensions = '3D';
  fine.inputs.get('Scale').default_value = scale * 6.0;
  fine.inputs.get('Detail').default_value = 8.0;
  fine.inputs.get('Roughness').default_value = 0.72;
  const c3 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c3.outputs.get('Object'), fine.inputs.get('Vector'));
  const bumpNode = nt.nodes.new('ShaderNodeBump');
  bumpNode.inputs.get('Strength').default_value = bump;
  bumpNode.inputs.get('Distance').default_value = 0.06;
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
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = scale;
  n.inputs.get('Detail').default_value = 8.0;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.30;
  ramp.color_ramp.elements[0].color = [tint[0]*0.28, tint[1]*0.26, tint[2]*0.22, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [tint[0], tint[1], tint[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.55;
  b.inputs.get('Distance').default_value = 0.05;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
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
  bsdf.inputs.get('Metallic').default_value = 0.93;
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
  bsdf.inputs.get('Base Color').default_value = [0.03, 0.012, 0.002, 1];
  bsdf.inputs.get('Roughness').default_value = 0.85;
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 6.0;
  n.inputs.get('Detail').default_value = 4.0;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [0.55, 0.04, 0.005, 1];
  ramp.color_ramp.elements[1].position = 0.74;
  ramp.color_ramp.elements[1].color = [1.0, 0.34, 0.055, 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Emission Color'));
  bsdf.inputs.get('Emission Strength').default_value = 2.5;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function stainedGlassMat(name) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [0.02, 0.005, 0.003, 1];
  bsdf.inputs.get('Roughness').default_value = 0.32;
  const c1 = nt.nodes.new('ShaderNodeTexCoord');
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 3.2;
  n.inputs.get('Detail').default_value = 7.0;
  n.inputs.get('Roughness').default_value = 0.65;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.26;
  ramp.color_ramp.elements[0].color = [0.10, 0.003, 0.001, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [0.62, 0.035, 0.007, 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  const vor = nt.nodes.new('ShaderNodeTexVoronoi');
  vor.feature = 'DISTANCE_TO_EDGE';
  vor.inputs.get('Scale').default_value = 5.2;
  nt.links.new(c1.outputs.get('Object'), vor.inputs.get('Vector'));
  const vramp = nt.nodes.new('ShaderNodeValToRGB');
  vramp.color_ramp.elements[0].position = 0.006;
  vramp.color_ramp.elements[0].color = [0.02, 0.01, 0.008, 1];
  vramp.color_ramp.elements[1].position = 0.055;
  vramp.color_ramp.elements[1].color = [1, 1, 1, 1];
  nt.links.new(vor.outputs.get('Distance'), vramp.inputs.get('Fac'));
  const mix = nt.nodes.new('ShaderNodeMix');
  mix.data_type = 'RGBA';
  mix.blend_type = 'MULTIPLY';
  mix.inputs.get('Factor').default_value = 0.90;
  nt.links.new(ramp.outputs.get('Color'), mix.inputs.get('A'));
  nt.links.new(vramp.outputs.get('Color'), mix.inputs.get('B'));
  nt.links.new(mix.outputs.get('Result'), bsdf.inputs.get('Emission Color'));
  bsdf.inputs.get('Emission Strength').default_value = 1.25;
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
  n.inputs.get('Scale').default_value = 5.0;
  n.inputs.get('Detail').default_value = 9.0;
  nt.links.new(c1.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.28;
  ramp.color_ramp.elements[0].color = [col[0]*0.20, col[1]*0.18, col[2]*0.18, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [col[0], col[1], col[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const f = nt.nodes.new('ShaderNodeTexNoise');
  f.inputs.get('Scale').default_value = 30.0;
  f.inputs.get('Detail').default_value = 5.0;
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.5;
  b.inputs.get('Distance').default_value = 0.04;
  nt.links.new(f.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function woodMat(name) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Roughness').default_value = 0.82;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  const mp = nt.nodes.new('ShaderNodeMapping');
  mp.inputs.get('Scale').default_value = [8.0, 8.0, 0.8];
  nt.links.new(c.outputs.get('Object'), mp.inputs.get('Vector'));
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 3.0;
  n.inputs.get('Detail').default_value = 8.0;
  nt.links.new(mp.outputs.get('Vector'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [0.012, 0.008, 0.006, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [0.075, 0.045, 0.028, 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = 0.55;
  b.inputs.get('Distance').default_value = 0.04;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

const stone = stoneMat('CathedralStone', [0.145, 0.140, 0.132], 0.84, 0.72, 1.9);
const stoneDark = stoneMat('CathedralSurf', [0.072, 0.074, 0.078], 0.82, 0.62, 1.6);
const floorMat = stoneMat('CathedralFloor', [0.078, 0.080, 0.082], 0.33, 0.55, 2.8);
const effigyStone = stoneMat('EffigyStone', [0.20, 0.19, 0.175], 0.76, 0.58, 3.4);
const bone = boneMat('Bone', [0.42, 0.37, 0.28], 0.72, 4.8);
const iron = metalMat('Iron', [0.055, 0.052, 0.050], 0.46, 0.34);
const steel = metalMat('Steel', [0.17, 0.16, 0.145], 0.36, 0.25);
const wood = woodMat('PewWood');
const voidMat = glowMat('Void', [0, 0, 0], 0.0);
const flame = flameMat('CandleFlame');
const wax = boneMat('CandleWax', [0.54, 0.47, 0.34], 0.50, 8.0);
const glass = stainedGlassMat('StainedGlass');
const coldGlass = glowMat('ColdGlass', [0.16, 0.34, 0.72], 1.35);
const cloth = clothMat('CrimsonCloth', [0.10, 0.017, 0.015]);
const bark = stoneMat('RootBark', [0.035, 0.028, 0.022], 0.92, 0.9, 5.0);

function assign(ob, mat) { ob.data.materials.append(mat); return ob; }
function addCube(name, loc, half, mat, bevel, rot, disp) {
  bpy.ops.mesh.primitive_cube_add({location: loc, rotation: rot || [0,0,0], scale: half});
  const ob = C.active_object;
  ob.name = name;
  if (bevel && bevel > 0) {
    const m = ob.modifiers.new('Bevel', 'BEVEL');
    m.width = bevel;
    m.segments = 2;
    m.limit_method = 'ANGLE';
  }
  if (disp && disp > 0) {
    const tex = D.textures.new(name + '_dt', 'CLOUDS');
    tex.noise_scale = 0.65;
    const dm = ob.modifiers.new('Displace', 'DISPLACE');
    dm.texture = tex;
    dm.strength = disp;
    dm.texture_coords = 'GLOBAL';
  }
  if (mat) assign(ob, mat);
  return ob;
}
function addCyl(name, loc, radius, depth, verts, mat, rot, smooth) {
  bpy.ops.mesh.primitive_cylinder_add({vertices: verts || 18, radius: radius, depth: depth, location: loc, rotation: rot || [0,0,0]});
  const ob = C.active_object;
  ob.name = name;
  if (smooth) ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}
function addSphere(name, loc, radius, mat, scale, rot, smooth, subdiv) {
  if (subdiv === 'uv') {
    bpy.ops.mesh.primitive_uv_sphere_add({segments: 28, ring_count: 14, radius: radius, location: loc});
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
function addCone(name, loc, r1, r2, depth, mat, rot, verts, smooth) {
  bpy.ops.mesh.primitive_cone_add({vertices: verts || 16, radius1: r1, radius2: r2, depth: depth, location: loc, rotation: rot || [0,0,0]});
  const ob = C.active_object;
  ob.name = name;
  if (smooth) ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}
function addTorus(name, loc, major, minor, rot, mat) {
  bpy.ops.mesh.primitive_torus_add({major_radius: major, minor_radius: minor, major_segments: 36, minor_segments: 10, location: loc, rotation: rot || [0,0,0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.shade_smooth();
  if (mat) assign(ob, mat);
  return ob;
}
function addBarXZ(name, x1, z1, x2, z2, y, halfDepth, halfWidth, mat, bevel) {
  const dx = x2 - x1, dz = z2 - z1;
  const len = Math.sqrt(dx*dx + dz*dz);
  const ang = Math.atan2(dz, dx);
  return addCube(name, [(x1+x2)*0.5, y, (z1+z2)*0.5], [len*0.5, halfDepth, halfWidth], mat, bevel || 0.02, [0, -ang, 0], 0.01);
}
function addBarXY(name, x1, y1, x2, y2, z, halfDepth, halfWidth, mat, bevel) {
  const dx = x2 - x1, dy = y2 - y1;
  const len = Math.sqrt(dx*dx + dy*dy);
  const ang = Math.atan2(dy, dx);
  return addCube(name, [(x1+x2)*0.5, (y1+y2)*0.5, z], [len*0.5, halfWidth, halfDepth], mat, bevel || 0.02, [0, 0, ang], 0.01);
}
function addLight(name, loc, color, energy, radius) {
  bpy.ops.object.light_add({type: 'POINT', location: loc});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  ob.data.shadow_soft_size = radius || 0.2;
  return ob;
}
function addArea(name, loc, rot, color, energy, size) {
  bpy.ops.object.light_add({type: 'AREA', location: loc, rotation: rot || [0,0,0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  ob.data.size = size;
  return ob;
}
function aimArea(name, loc, target, color, energy, size, sizey) {
  bpy.ops.object.light_add({type: 'AREA', location: loc});
  const ob = C.active_object;
  ob.name = name;
  ob.data.color = color;
  ob.data.energy = energy;
  if (sizey && sizey > 0) {
    ob.data.shape = 'RECTANGLE';
    ob.data.size = size;
    ob.data.size_y = sizey;
  } else {
    ob.data.size = size;
  }
  const dir = new Vector(target).sub(new Vector(loc)).normalize();
  ob.rotation_euler = dir.to_track_quat('-Z', 'Y').to_euler();
  return ob;
}

for (let ix = 0; ix < 12; ix++) {
  for (let iy = 0; iy < 15; iy++) {
    const x = -8.2 + ix * 1.52 + rr(-0.03, 0.03);
    const y = -9.0 + iy * 1.48 + rr(-0.03, 0.03);
    const hz = rr(0.09, 0.14);
    if (rnd() < 0.035) continue;
    addCube('Slab_' + ix + '_' + iy, [x, y, -hz + rr(-0.015, 0.012)], [0.71, 0.69, hz], floorMat, 0.03, [0, 0, rr(-0.016, 0.016)], 0.02);
  }
}
addCube('FloorBase', [0, 0, -0.34], [11, 14, 0.20], stoneDark, 0.1, [0,0,0], 0.04);

addCube('SideWallL', [-9.0, 2.0, 5.6], [1.0, 14.5, 5.6], stoneDark, 0.06, [0,0,0], 0.08);
addCube('SideWallR', [9.4, 2.0, 5.6], [1.0, 14.5, 5.6], stoneDark, 0.06, [0,0,0], 0.08);
addCube('Ceiling', [0, 2.0, 11.55], [10.5, 14.5, 0.4], stoneDark, 0.07, [0,0,0], 0.09);

const AX = 0.8;
const AY = 10.45;
addCube('ApseWallL', [AX - 5.0, AY, 5.6], [2.0, 0.6, 5.6], stoneDark, 0.06, [0,0,0], 0.07);
addCube('ApseWallR', [AX + 5.0, AY, 5.6], [2.0, 0.6, 5.6], stoneDark, 0.06, [0,0,0], 0.07);
addCube('ApseWallTop', [AX, AY, 10.6], [3.1, 0.6, 0.9], stoneDark, 0.06, [0,0,0], 0.07);
addCube('ApseWallBack', [AX, AY + 0.45, 5.6], [6.8, 0.25, 5.6], stoneDark, 0.04, [0,0,0], 0.04);

const WX = AX;
const WZ = 6.55;
const WR = 2.55;
const WY = 10.0;
addCyl('RoseGlass', [WX, WY + 0.28, WZ], WR - 0.05, 0.06, 64, glass, [Math.PI / 2, 0, 0], false);
addTorus('RoseOuterFrame', [WX, WY, WZ], WR, 0.17, [Math.PI / 2, 0, 0], stone);
addTorus('RoseOuterTrim', [WX, WY - 0.12, WZ], WR + 0.18, 0.07, [Math.PI / 2, 0, 0], stoneDark);
addTorus('RoseInnerRing', [WX, WY - 0.03, WZ], 1.55, 0.11, [Math.PI / 2, 0, 0], stone);
addTorus('RoseHubRing', [WX, WY - 0.05, WZ], 0.48, 0.12, [Math.PI / 2, 0, 0], stone);
addCyl('RoseHub', [WX, WY - 0.02, WZ], 0.44, 0.26, 32, stone, [Math.PI / 2, 0, 0], false);
for (let k = 0; k < 12; k++) {
  const a = k / 12 * Math.PI * 2 + Math.PI / 12;
  addBarXZ('RoseSpoke_' + k, WX + Math.cos(a) * 0.45, WZ + Math.sin(a) * 0.45, WX + Math.cos(a) * (WR - 0.06), WZ + Math.sin(a) * (WR - 0.06), WY - 0.04, 0.11, 0.07, stone, 0.02);
  const rr1 = 1.98;
  const cx1 = WX + Math.cos(a) * rr1;
  const cz1 = WZ + Math.sin(a) * rr1;
  addTorus('RosePetal_' + k, [cx1, WY - 0.05, cz1], 0.37, 0.085, [Math.PI / 2, 0, 0], stone);
}
for (let k = 0; k < 8; k++) {
  const a = k / 8 * Math.PI * 2;
  const rr2 = 1.04;
  addTorus('RoseInnerPetal_' + k, [WX + Math.cos(a) * rr2, WY - 0.04, WZ + Math.sin(a) * rr2], 0.24, 0.065, [Math.PI / 2, 0, 0], stone);
}
for (const side of [-1, 1]) {
  for (const off of [0.28, 0.45]) {
    addCube('LancetGlass_' + side + '_' + off, [WX + side * (4.75 + off), AY - 0.02, 5.0], [0.25, 0.04, 1.9], glass, 0, [0,0,0], 0);
  }
  addBarXZ('LancetFrameL_' + side, WX + side * 5.2, 3.0, WX + side * 5.2, 6.45, AY - 0.14, 0.18, 0.09, stone, 0.02);
  addBarXZ('LancetFrameR_' + side, WX + side * 5.2, 3.0, WX + side * 5.2, 6.45, AY - 0.14, 0.18, 0.09, stone, 0.02);
  addBarXZ('LancetFrameS_' + side, WX + side * 5.2, 5.2, WX + side * 5.2, 5.2, AY - 0.14, 0.02, 0.02, stone, 0.01);
  for (const zz of [3.0, 6.45]) {
    addBarXZ('LancetTop_' + side + '_' + zz, WX + side * 4.95, zz, WX + side * 5.45, zz, AY - 0.14, 0.18, 0.08, stone, 0.02);
  }
}

const archX = [-5.4, 6.6];
const archY = [-4.2, 0.6, 5.2];
const colH = 6.55;
for (const y of archY) {
  for (const cx of archX) {
    const side = cx < 0 ? 'L' : 'R';
    const tag = side + '_' + y;
    addCube('ColBase1_' + tag, [cx, y, 0.24], [1.02, 1.02, 0.24], stoneDark, 0.08, [0, 0, 0], 0.03);
    addCube('ColBase2_' + tag, [cx, y, 0.56], [0.82, 0.82, 0.14], stone, 0.06, [0, 0, 0], 0.025);
    addCyl('ColCore_' + tag, [cx, y, 3.65], 0.56, 5.9, 24, stone, [0,0,0], true);
    for (let s = 0; s < 6; s++) {
      const a = s / 6 * Math.PI * 2 + 0.2;
      addCyl('ColShaft_' + tag + '_' + s, [cx + Math.cos(a) * 0.66, y + Math.sin(a) * 0.66, 3.65], 0.135, 5.9, 10, stone, [0,0,0], true);
    }
    addTorus('ColBandLow_' + tag, [cx, y, 1.25], 0.68, 0.09, [0,0,0], stoneDark);
    addTorus('ColBandHigh_' + tag, [cx, y, 5.75], 0.68, 0.09, [0,0,0], stoneDark);
    addCube('ColCap1_' + tag, [cx, y, 6.75], [0.94, 0.94, 0.25], stone, 0.09, [0,0,0], 0.03);
    addCube('ColCap2_' + tag, [cx, y, 7.05], [1.12, 1.08, 0.14], stoneDark, 0.07, [0,0,0], 0.02);
  }
}

function pointedArchBlocks(name, xl, xr, y, zSpring, zApex, depth, mat) {
  const xm = (xl + xr) * 0.5;
  const n = 10;
  for (let k = 0; k < n; k++) {
    const t0 = (k + 0.5) / n;
    const t = t0;
    const x1 = xl + (xm - xl) * t;
    const z1 = zSpring + (zApex - zSpring) * Math.sin(t * Math.PI * 0.5) + 0.35 * Math.sin(t * Math.PI) * (1.0 - t) * 0.4;
    const ang1 = Math.atan2((z1 - zSpring) / Math.max(0.01, x1 - xl), 1.0);
    addCube(name + '_L' + k, [x1, y, z1], [0.66, depth, 0.30], mat, 0.05, [0, -ang1 * 0.9, 0], 0.035);
    const x2 = xr - (xr - xm) * t;
    addCube(name + '_R' + k, [x2, y, z1], [0.66, depth, 0.30], mat, 0.05, [0, ang1 * 0.9, 0], 0.035);
  }
}
for (const y of archY) {
  pointedArchBlocks('NaveArch_' + y, -5.4, 6.6, y, 6.45, 10.55, 0.48, stoneDark);
}
pointedArchBlocks('ApseArch', AX - 4.4, AX + 4.4, AY - 0.25, 3.5, 10.15, 0.42, stone);

const CX = AX;
const CY = 7.75;
addCube('Dais1', [CX + 0.15, 6.95, 0.10], [3.9, 2.0, 0.10], stoneDark, 0.05, [0,0,0], 0.025);
addCube('Dais2', [CX + 0.15, 7.2, 0.26], [3.55, 1.75, 0.10], stone, 0.05, [0,0,0], 0.025);
addCube('Dais3', [CX + 0.15, 7.45, 0.42], [3.2, 1.5, 0.10], stoneDark, 0.05, [0,0,0], 0.025);
addCube('TombBase', [CX + 0.2, CY, 0.80], [2.32, 0.92, 0.38], stoneDark, 0.07, [0,0,0], 0.04);
addCube('TombSlab', [CX + 0.2, CY, 1.24], [2.52, 1.05, 0.10], stone, 0.06, [0,0,0], 0.035);
for (let k = 0; k < 5; k++) {
  const px = CX - 1.55 + k * 0.88;
  addBarXZ('TombArcL_' + k, px - 0.34, 0.58, px, 1.0, CY - 0.935, 0.035, 0.045, stone, 0.015);
  addBarXZ('TombArcR_' + k, px, 1.0, px + 0.34, 0.58, CY - 0.935, 0.035, 0.045, stone, 0.015);
  addCyl('TombCol_' + k, [px - 0.34, CY - 0.94, 0.80], 0.05, 0.44, 8, stone, [0,0,0], true);
  addCyl('TombColB_' + k, [px + 0.34, CY - 0.94, 0.80], 0.05, 0.44, 8, stone, [0,0,0], true);
}

const effParts = [];
function effSph(loc, scale, rot) {
  const ob = addSphere('Eff_' + effParts.length, loc, 1.0, effigyStone, scale, rot || [0,0,0], true, 'uv');
  effParts.push(ob);
  return ob;
}
function effCyl(loc, radius, depth, rot, scale) {
  const ob = addCyl('Eff_' + effParts.length, loc, radius, depth, 20, effigyStone, rot || [0,0,0], true);
  if (scale) ob.scale = scale;
  effParts.push(ob);
  return ob;
}
const EZ = 1.58;
effSph([CX - 1.48, CY, EZ - 0.04], [0.30, 0.25, 0.23]);
effSph([CX - 1.24, CY, EZ], [0.26, 0.33, 0.22]);
effSph([CX - 0.92, CY, EZ + 0.02], [0.34, 0.40, 0.25]);
effSph([CX - 0.62, CY, EZ + 0.04], [0.68, 0.52, 0.30]);
effSph([CX - 0.78, CY - 0.46, EZ + 0.10], [0.30, 0.24, 0.22]);
effSph([CX - 0.78, CY + 0.46, EZ + 0.10], [0.30, 0.24, 0.22]);
effSph([CX - 0.12, CY, EZ - 0.02], [0.58, 0.44, 0.25]);
effSph([CX + 0.34, CY, EZ - 0.03], [0.44, 0.44, 0.25]);
effSph([CX + 0.82, CY - 0.20, EZ - 0.06], [0.66, 0.20, 0.20]);
effSph([CX + 0.82, CY + 0.20, EZ - 0.06], [0.66, 0.20, 0.20]);
effSph([CX + 1.22, CY - 0.20, EZ - 0.03], [0.18, 0.19, 0.18]);
effSph([CX + 1.22, CY + 0.20, EZ - 0.03], [0.18, 0.19, 0.18]);
effSph([CX + 1.56, CY - 0.19, EZ - 0.08], [0.56, 0.18, 0.18]);
effSph([CX + 1.56, CY + 0.19, EZ - 0.08], [0.56, 0.18, 0.18]);
effSph([CX + 2.06, CY - 0.17, EZ - 0.10], [0.20, 0.20, 0.14]);
effSph([CX + 2.06, CY + 0.17, EZ - 0.10], [0.20, 0.20, 0.14]);
for (let f = 0; f < 7; f++) {
  const fy = -0.50 + f * 0.167;
  effSph([CX + 0.45, CY + fy, EZ - 0.10 - Math.abs(fy) * 0.04], [1.42 - Math.abs(fy) * 0.35, 0.085, 0.085]);
  effSph([CX - 0.35, CY + fy * 0.78, EZ + 0.01], [0.72, 0.07, 0.075]);
}
for (const side of [-1, 1]) {
  effSph([CX - 0.62, CY + side * 0.46, EZ + 0.09], [0.45, 0.16, 0.17], [0, 0, side * 0.35]);
  effSph([CX - 0.20, CY + side * 0.20, EZ + 0.16], [0.34, 0.14, 0.14], [0, 0, side * 0.65]);
  effSph([CX - 0.04, CY + side * 0.02, EZ + 0.20], [0.16, 0.14, 0.12]);
  effSph([CX + 0.55, CY + side * 0.44, EZ - 0.02], [0.56, 0.12, 0.13]);
}
effCyl([CX - 1.48, CY, EZ + 0.16], 0.24, 0.08, [0,0,0], [1.0, 1.0, 0.9]);
bpy.ops.mesh.primitive_torus_add({major_radius: 0.25, minor_radius: 0.045, major_segments: 24, minor_segments: 8, location: [CX - 1.48, CY, EZ + 0.20]});
const crown = C.active_object;
crown.name = 'Eff_crown';
crown.data.materials.append(effigyStone);
effParts.push(crown);
for (const [dx, dy] of [[0.14,0],[0.10,0.10],[0,0.14],[-0.10,0.10],[-0.14,0],[-0.10,-0.10],[0,-0.14],[0.10,-0.10]]) {
  effCyl([CX - 1.48 + dx, CY + dy, EZ + 0.27], 0.026, 0.16, [0,0,0], null);
}
bpy.ops.object.select_all({action: 'DESELECT'});
for (const o of effParts) o.select_set(true);
C.view_layer.objects.active = effParts[0];
bpy.ops.object.join({}, {active_object: effParts[0], selected_objects: effParts});
const eff = C.active_object;
eff.name = 'TombEffigy';
eff.data.materials.clear();
eff.data.materials.append(effigyStone);
const rem = eff.modifiers.new('Remesh', 'REMESH');
rem.mode = 'VOXEL';
rem.voxel_size = 0.026;
rem.use_smooth_shade = true;
const sm = eff.modifiers.new('Smooth', 'SMOOTH');
sm.factor = 0.45;
sm.iterations = 2;
const dtex = D.textures.new('EffigyDisplace', 'CLOUDS');
dtex.noise_scale = 0.35;
const dsp = eff.modifiers.new('Displace', 'DISPLACE');
dsp.texture = dtex;
dsp.strength = 0.025;
dsp.texture_coords = 'GLOBAL';

addCube('EffigySword', [CX + 0.94, CY - 0.02, EZ + 0.22], [1.18, 0.075, 0.045], steel, 0.02, [0, 0, 0.015], 0.0);
addCube('EffigyGuard', [CX - 0.18, CY, EZ + 0.22], [0.075, 0.40, 0.07], iron, 0.02, [0, 0, 0], 0);
addCyl('EffigyGrip', [CX - 0.40, CY, EZ + 0.23], 0.055, 0.38, 12, iron, [0, 0, 0], true);
addSphere('EffigyPommel', [CX - 0.62, CY, EZ + 0.23], 0.10, iron, [1,1,0.8], [0,0,0], true, 'uv');
addCyl('EffigySwordTip', [CX + 2.10, CY, EZ + 0.21], 0.01, 0.26, 4, steel, [0, 0, -Math.PI / 2], false).scale = [1.3, 1.0, 1.0];

function addSkull(name, x, y, z, sc, yaw) {
  addSphere(name + '_C', [x, y, z + 0.17 * sc], 0.15 * sc, bone, [1.05, 1.05, 0.95], [0, 0, yaw], true, 'uv');
  addCube(name + '_J', [x - Math.sin(yaw) * 0.045 * sc, y + Math.cos(yaw) * 0.045 * sc, z + 0.055 * sc], [0.07 * sc, 0.05 * sc, 0.042 * sc], bone, 0.012, [0, 0, yaw], 0);
  const ex = Math.sin(yaw) * 0.072 * sc;
  const ey = -Math.cos(yaw) * 0.072 * sc;
  addSphere(name + '_EL', [x + ex + Math.cos(yaw) * 0.047 * sc, y + ey + Math.sin(yaw) * 0.047 * sc, z + 0.20 * sc], 0.033 * sc, voidMat, [1, 0.8, 1], [0,0,0], true, 'uv');
  addSphere(name + '_ER', [x + ex - Math.cos(yaw) * 0.047 * sc, y + ey - Math.sin(yaw) * 0.047 * sc, z + 0.20 * sc], 0.033 * sc, voidMat, [1, 0.8, 1], [0,0,0], true, 'uv');
}
let skullN = 0;
const piles = [
  [CX - 2.0, 6.3, 5, 0.8], [CX + 2.1, 6.2, 5, 0.8], [CX - 3.2, 7.9, 4, 0.85], [CX + 3.3, 8.0, 4, 0.85],
  [-4.4, 2.2, 4, 0.9], [4.7, 2.8, 4, 0.9], [-4.0, -2.2, 5, 0.95], [4.2, -1.6, 4, 0.9]
];
for (const [px, py, cnt, sc0] of piles) {
  for (let i = 0; i < cnt; i++) {
    addSkull('Skull_' + skullN, px + rr(-0.42, 0.42), py + rr(-0.42, 0.42), rr(0.02, 0.16) + (i > 1 ? rr(0.08, 0.15) : 0), sc0 * rr(0.78, 1.05), rr(0, 6.28));
    skullN++;
  }
}

function addCandleCluster(name, cx, cy, cz, sc, count) {
  for (let i = 0; i < count; i++) {
    const x = cx + rr(-0.34, 0.34) * sc;
    const y = cy + rr(-0.28, 0.28) * sc;
    const h = rr(0.15, 0.46) * sc;
    addCyl(name + '_Wax_' + i, [x, y, cz + h * 0.5], rr(0.022, 0.038) * sc, h, 8, wax, [0,0,0], true);
    addCone(name + '_Flame_' + i, [x, y, cz + h + 0.05 * sc], 0.0, 0.03 * sc, 0.11 * sc, flame, [0,0,0], 8, true);
  }
}
addCandleCluster('CandlesL1', CX - 2.25, CY - 0.6, 0.36, 1.0, 7);
addCandleCluster('CandlesR1', CX + 2.65, CY - 0.55, 0.36, 1.0, 7);
addCandleCluster('CandlesL2', CX - 1.85, CY - 0.55, 0.53, 0.9, 6);
addCandleCluster('CandlesR2', CX + 2.15, CY - 0.5, 0.53, 0.9, 6);
addCandleCluster('CandlesTomL', CX - 2.85, 6.15, 0.20, 1.0, 6);
addCandleCluster('CandlesTomR', CX + 3.0, 6.15, 0.20, 1.0, 6);
addCandleCluster('CandlesNearL', -3.6, 1.4, 0.02, 1.1, 7);
addCandleCluster('CandlesNearR', 3.8, 2.0, 0.02, 1.0, 6);
addLight('CandleLightL', [CX - 2.25, CY - 0.6, 1.0], [1.0, 0.28, 0.07], 55, 0.4);
addLight('CandleLightR', [CX + 2.6, CY - 0.55, 1.0], [1.0, 0.26, 0.065], 55, 0.4);
addLight('CandleLightMid', [CX, CY - 0.6, 1.15], [1.0, 0.30, 0.08], 45, 0.35);
addLight('CandleNearL', [-3.6, 1.4, 0.7], [1.0, 0.28, 0.07], 60, 0.35);
addLight('CandleNearR', [3.8, 2.0, 0.7], [1.0, 0.26, 0.065], 55, 0.35);

addCube('Runner', [CX + 0.15, 5.35, 0.018], [0.86, 1.75, 0.014], cloth, 0.012, [0, 0, 0.02], 0.04);
addCube('RunnerTorn', [CX - 0.55, 3.85, 0.016], [0.36, 0.75, 0.012], cloth, 0.01, [0, 0, -0.35], 0.04);

for (const side of [-1, 1]) {
  for (const y of [1.4, 5.6]) {
    const px = side * 6.75;
    addCube('Banner_' + side + '_' + y, [px - side * 0.18, y, 7.7], [0.04, 0.55, 1.75], cloth, 0.02, [0, 0, side * 0.12], 0.20);
    addCube('BannerTail_' + side + '_' + y, [px - side * 0.18, y + 0.2, 5.55], [0.035, 0.25, 0.75], cloth, 0.02, [0.08, 0, side * 0.12], 0.18);
    addCyl('BannerRod_' + side + '_' + y, [px - side * 0.18, y, 9.42], 0.05, 1.35, 10, iron, [Math.PI / 2, 0, 0], true);
  }
}

function addCenser(name, cx, cy, cz, drop, sc) {
  for (let l = 0; l < Math.floor(drop / 0.30); l++) {
    const rot = l % 2 === 0 ? [Math.PI / 2, 0, 0] : [Math.PI / 2, 0, Math.PI / 2];
    addTorus(name + '_Chain_' + l, [cx + rr(-0.015, 0.015), cy, 11.25 - l * 0.30], 0.095, 0.026, rot, iron);
  }
  addCone(name + '_Canopy', [cx, cy, cz + 0.35 * sc], 0.12 * sc, 0.42 * sc, 0.34 * sc, iron, [Math.PI, 0, 0], 12, true);
  addSphere(name + '_Body', [cx, cy, cz], 0.34 * sc, iron, [1.0, 1.0, 1.15], [0,0,0], true, 'uv');
  addTorus(name + '_Ring', [cx, cy, cz - 0.14 * sc], 0.34 * sc, 0.045 * sc, [0,0,0], iron);
  addSphere(name + '_Ember', [cx, cy, cz + 0.05 * sc], 0.16 * sc, glowMat(name + '_Glow', [1.0, 0.13, 0.02], 1.2), [1,1,0.7], [0,0,0], false);
}
addCenser('CenserL', -2.4, 3.4, 6.35, 4.6, 1.0);
addCenser('CenserR', 3.3, 4.8, 6.85, 4.0, 0.9);

for (const side of [-1, 1]) {
  for (const wy of [0.6, 5.0]) {
    const wx = side < 0 ? -8.93 : 9.30;
    addCube('ColdLancet_' + side + '_' + wy, [wx, wy, 5.65], [0.035, 0.42, 1.48], coldGlass, 0, [0, 0, 0], 0);
    addCube('ColdLancetBar_' + side + '_' + wy, [wx - side * 0.02, wy, 5.65], [0.05, 0.035, 1.50], iron, 0, [0, 0, 0], 0);
    addCube('ColdLancetBar2_' + side + '_' + wy, [wx - side * 0.02, wy, 5.15], [0.05, 0.44, 0.035], iron, 0, [0, 0, 0], 0);
    addCube('ColdLancetBase_' + side + '_' + wy, [wx, wy, 4.12], [0.10, 0.54, 0.09], stone, 0.02, [0,0,0], 0.01);
    addCube('ColdLancetTop_' + side + '_' + wy, [wx, wy, 7.16], [0.10, 0.54, 0.09], stone, 0.02, [0,0,0], 0.01);
  }
}
aimArea('ColdLancetLightL', [-8.4, 2.8, 5.6], [2.5, 3.0, 0.6], [0.16, 0.32, 0.65], 700, 2.4, 3.2);
aimArea('ColdLancetLightR', [8.7, 2.8, 5.6], [-1.5, 3.0, 0.6], [0.14, 0.30, 0.62], 600, 2.4, 3.2);

function addRoot(name, pts, r0, r1) {
  for (let i = 0; i < pts.length - 1; i++) {
    const t0 = i / (pts.length - 1);
    const t1 = (i + 1) / (pts.length - 1);
    const a = r0 + (r1 - r0) * t0;
    const b = r0 + (r1 - r0) * t1;
    const p1 = new Vector(pts[i]);
    const p2 = new Vector(pts[i + 1]);
    const d = p2.sub(p1);
    const len = d.length;
    const dir = d.div(len);
    const rot = dir.to_track_quat('Z', 'Y').to_euler();
    const mid = p1.add(p2).mul(0.5);
    addCone(name + '_' + i, [mid.x, mid.y, mid.z], a, b, len, bark, [rot.x, rot.y, rot.z], 9, true);
  }
}
addRoot('RootL1', [[-8.2,-5.6,0.12],[-7.0,-4.5,0.20],[-6.0,-3.8,0.16],[-5.0,-3.2,0.08],[-4.3,-2.8,0.02]], 0.16, 0.025);
addRoot('RootL2', [[-8.0,-2.8,0.14],[-7.0,-1.5,0.24],[-6.2,-0.2,0.30],[-6.0,1.0,0.46],[-5.9,2.2,0.75]], 0.13, 0.02);
addRoot('RootR1', [[8.6,-4.8,0.12],[7.5,-3.4,0.20],[6.6,-2.3,0.14],[5.8,-1.5,0.05]], 0.15, 0.025);
addRoot('RootR2', [[8.4,-1.0,0.14],[7.6,0.4,0.28],[7.0,1.8,0.42],[6.8,2.8,0.62]], 0.13, 0.02);
addRoot('RootR3', [[8.2,3.4,0.12],[7.2,4.0,0.18],[6.4,4.4,0.10],[5.8,4.7,0.02]], 0.12, 0.02);

for (let i = 0; i < 12; i++) {
  const x = rr(-7.5, 7.8);
  const y = rr(-6.5, 6.2);
  if (Math.abs(x - CX) < 4.0 && y > 5.0) continue;
  const sx = rr(0.25, 0.65), sy = rr(0.22, 0.55), sz = rr(0.15, 0.35);
  addCube('Rubble_' + i, [x, y, sz * 0.6], [sx, sy, sz], stoneDark, 0.05, [rr(-0.2,0.2), rr(-0.2,0.2), rr(0,3.1)], 0.04);
}

aimArea('WindowRedBeam', [WX, AY - 0.9, WZ - 0.1], [-0.5, -2.0, 1.6], [1.0, 0.075, 0.02], 620, 3.5);
aimArea('WindowRedLow', [WX, AY - 1.2, WZ - 1.2], [WX - 0.8, 5.5, 0.8], [1.0, 0.055, 0.012], 230, 3.0);
addLight('ApseFill', [AX, 8.8, 5.4], [1.0, 0.09, 0.025], 28, 0.8);
aimArea('MoonBeamL', [-5.2, 0.5, 11.2], [0.8, 3.5, 0.0], [0.13, 0.27, 0.56], 2400, 3.0, 5.2);
aimArea('MoonBeamR', [4.8, 5.8, 11.2], [0.5, 3.0, 0.0], [0.12, 0.25, 0.54], 1500, 2.6, 4.6);
aimArea('NearCoolRim', [-1.5, -5.0, 8.8], [AX, 6.5, 2.0], [0.16, 0.30, 0.60], 1000, 3.5);
aimArea('TombColdRim', [-1.2, 4.0, 5.2], [CX + 0.3, CY, 1.5], [0.20, 0.34, 0.62], 260, 2.2);
aimArea('TombWarmRim', [CX + 2.0, 6.0, 2.2], [CX, CY, 1.5], [1.0, 0.36, 0.12], 120, 1.4);

const world = D.worlds.new('CathedralWorld');
scene.world = world;
world.use_nodes = true;
const wnt = world.node_tree;
wnt.nodes.clear();
const wout = wnt.nodes.new('ShaderNodeOutputWorld');
const wbg = wnt.nodes.new('ShaderNodeBackground');
wbg.inputs.get('Color').default_value = [0.0025, 0.003, 0.005, 1];
wbg.inputs.get('Strength').default_value = 0.14;
const wvol = wnt.nodes.new('ShaderNodeVolumeScatter');
wvol.inputs.get('Color').default_value = [0.22, 0.30, 0.44, 1];
wvol.inputs.get('Density').default_value = 0.016;
wvol.inputs.get('Anisotropy').default_value = 0.52;
wnt.links.new(wbg.outputs.get('Background'), wout.inputs.get('Surface'));
wnt.links.new(wvol.outputs.get('Volume'), wout.inputs.get('Volume'));

const camData = D.cameras.new('CathedralCam');
const cam = D.objects.new('CathedralCam', camData);
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [-3.05, -8.4, 1.68];
const target = [0.98, 8.0, 4.55];
const dir = new Vector(target).sub(cam.location).normalize();
cam.rotation_euler = dir.to_track_quat('-Z', 'Y').to_euler();
camData.lens = 19.5;
camData.sensor_width = 36.0;

const comp = D.node_groups.new('CathedralComp', 'CompositorNodeTree');
comp.interface.new_socket({name: 'Image', in_out: 'OUTPUT', socket_type: 'NodeSocketColor'});
scene.compositing_node_group = comp;
scene.render.use_compositing = true;
const rl = comp.nodes.new('CompositorNodeRLayers');
const glare = comp.nodes.new('CompositorNodeGlare');
glare.inputs.get('Type').default_value = 'Bloom';
glare.inputs.get('Threshold').default_value = 1.5;
glare.inputs.get('Strength').default_value = 0.20;
glare.inputs.get('Size').default_value = 0.55;
const cout = comp.nodes.new('NodeGroupOutput');
comp.links.new(rl.outputs.get('Image'), glare.inputs.get('Image'));
comp.links.new(glare.outputs.get('Image'), cout.inputs.get('Image'));

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_cathedral.blend'});
return {objects: D.objects.length};
