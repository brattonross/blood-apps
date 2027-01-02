const scene = C.scene;
scene.render.engine = 'CYCLES';
scene.cycles.samples = 96;
scene.cycles.use_denoising = true;
scene.cycles.device = 'GPU';
scene.render.resolution_x = 3440;
scene.render.resolution_y = 52;
scene.render.resolution_percentage = 100;
scene.render.image_settings.file_format = 'PNG';
scene.render.image_settings.color_mode = 'RGBA';
scene.render.film_transparent = true;
scene.view_settings.look = 'AgX - Medium High Contrast';
scene.view_settings.exposure = -0.25;

function metalMat(name, base, rough, bump) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Base Color').default_value = [base[0], base[1], base[2], 1];
  bsdf.inputs.get('Metallic').default_value = 0.92;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 26.0;
  n.inputs.get('Detail').default_value = 8.0;
  n.inputs.get('Roughness').default_value = 0.7;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c.outputs.get('Object'), n.inputs.get('Vector'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.012;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  const noise2 = nt.nodes.new('ShaderNodeTexNoise');
  noise2.inputs.get('Scale').default_value = 6.0;
  noise2.inputs.get('Detail').default_value = 5.0;
  const cmix = nt.nodes.new('ShaderNodeMix');
  cmix.data_type = 'RGBA';
  cmix.blend_type = 'MIX';
  cmix.inputs.get('Factor').default_value = 0.45;
  cmix.inputs.get('A').default_value = [base[0], base[1], base[2], 1];
  cmix.inputs.get('B').default_value = [base[0]*1.8 + 0.004, base[1]*1.75 + 0.003, base[2]*1.7 + 0.002, 1];
  nt.links.new(noise2.outputs.get('Fac'), cmix.inputs.get('Factor'));
  nt.links.new(cmix.outputs.get('Result'), bsdf.inputs.get('Base Color'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

function stoneMat(name, base, rough, bump) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Metallic').default_value = 0.22;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 18.0;
  n.inputs.get('Detail').default_value = 9.0;
  n.inputs.get('Roughness').default_value = 0.7;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [base[0]*0.35, base[1]*0.35, base[2]*0.35, 1];
  ramp.color_ramp.elements[1].position = 0.76;
  ramp.color_ramp.elements[1].color = [base[0], base[1], base[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const f = nt.nodes.new('ShaderNodeTexNoise');
  f.inputs.get('Scale').default_value = 60.0;
  f.inputs.get('Detail').default_value = 7.0;
  const c2 = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c2.outputs.get('Object'), f.inputs.get('Vector'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.012;
  nt.links.new(f.outputs.get('Fac'), b.inputs.get('Height'));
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
  bsdf.inputs.get('Base Color').default_value = [0.015, 0.008, 0.004, 1];
  bsdf.inputs.get('Roughness').default_value = 0.35;
  bsdf.inputs.get('Emission Color').default_value = [col[0], col[1], col[2], 1];
  bsdf.inputs.get('Emission Strength').default_value = strength;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

const darkIron = metalMat('DarkIron', [0.028, 0.027, 0.027], 0.56, 0.55);
const blackIron = metalMat('BlackIron', [0.011, 0.010, 0.010], 0.58, 0.45);
const bronze = metalMat('AgedBronze', [0.16, 0.095, 0.045], 0.44, 0.38);
const bronzeHi = metalMat('BrightBronze', [0.26, 0.165, 0.08], 0.38, 0.30);
const silver = metalMat('TarnishedSilver', [0.22, 0.215, 0.20], 0.34, 0.28);
const panelStone = stoneMat('PlaqueStone', [0.013, 0.012, 0.012], 0.82, 0.65);
const emblemGlow = glowMat('BarEmber', [1.0, 0.14, 0.025], 2.4);
const gemGlow = glowMat('BloodGem', [1.0, 0.045, 0.01], 1.9);

function addBox(name, loc, half, mat, bevel, rot) {
  bpy.ops.mesh.primitive_cube_add({location: loc, rotation: rot || [0, 0, 0], scale: half});
  const ob = C.active_object;
  ob.name = name;
  if (bevel && bevel > 0) {
    const m = ob.modifiers.new('Bevel', 'BEVEL');
    m.width = bevel;
    m.segments = 3;
    m.limit_method = 'ANGLE';
  }
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addSphere(name, loc, radius, mat, scale, rot, smooth) {
  bpy.ops.mesh.primitive_ico_sphere_add({subdivisions: 3, radius: radius, location: loc});
  const ob = C.active_object;
  ob.name = name;
  if (scale) ob.scale = scale;
  if (rot) ob.rotation_euler = rot;
  if (smooth !== false) ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addCyl(name, loc, radius, depth, mat, verts) {
  bpy.ops.mesh.primitive_cylinder_add({vertices: verts || 20, radius: radius, depth: depth, location: loc});
  const ob = C.active_object;
  ob.name = name;
  const m = ob.modifiers.new('Bevel', 'BEVEL');
  m.width = 0.008;
  m.segments = 2;
  ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addTorus(name, loc, major, minor, mat, rot) {
  bpy.ops.mesh.primitive_torus_add({major_radius: major, minor_radius: minor, major_segments: 40, minor_segments: 10, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addCone(name, loc, r1, r2, depth, mat, rot, verts) {
  bpy.ops.mesh.primitive_cone_add({vertices: verts || 12, radius1: r1, radius2: r2, depth: depth, location: loc, rotation: rot || [0, 0, 0]});
  const ob = C.active_object;
  ob.name = name;
  ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addBarXY(name, x1, y1, x2, y2, halfT, z, mat, bevel) {
  const dx = x2 - x1, dy = y2 - y1;
  const len = Math.sqrt(dx*dx + dy*dy);
  const ang = Math.atan2(dy, dx);
  return addBox(name, [(x1+x2)*0.5, (y1+y2)*0.5, z], [len*0.5, halfT, halfT], mat, bevel, [0, 0, ang]);
}

addBox('BarBody', [0, 0, 0.045], [17.2, 0.228, 0.045], darkIron, 0.016, [0, 0, 0]);
addBox('BarCenterBand', [0, 0, 0.092], [17.15, 0.105, 0.008], panelStone, 0.006, [0, 0, 0]);
addBox('BarTopRail', [0, 0.222, 0.088], [17.2, 0.020, 0.020], darkIron, 0.008, [0, 0, 0]);
addBox('BarTopBronze', [0, 0.243, 0.080], [17.2, 0.006, 0.008], bronze, 0.003, [0, 0, 0]);
addBox('BarBottomRail', [0, -0.212, 0.082], [17.2, 0.034, 0.030], blackIron, 0.010, [0, 0, 0]);
addBox('BarBottomBronze', [0, -0.181, 0.096], [17.19, 0.0075, 0.009], bronze, 0.003, [0, 0, 0]);
addBox('BarGrooveTop', [0, 0.128, 0.095], [17.12, 0.006, 0.006], blackIron, 0.003, [0, 0, 0]);
addBox('BarGrooveBottom', [0, -0.128, 0.095], [17.12, 0.006, 0.006], blackIron, 0.003, [0, 0, 0]);

for (let i = 0; i < 56; i++) {
  const x = -16.65 + i * 0.605;
  if (Math.abs(x) < 2.05) continue;
  addSphere('TopRivet_' + i, [x, 0.222, 0.108], 0.024, darkIron, [1.0, 1.0, 0.62], [0, 0, 0], true);
  addSphere('BotRivet_' + i, [x, -0.214, 0.106], 0.022, blackIron, [1.0, 1.0, 0.60], [0, 0, 0], true);
}
for (const x of [-13.5, -12.0, -10.5, -9.0, -7.5, -6.0, -4.5, -3.0, 3.0, 4.5, 6.0, 7.5, 9.0, 10.5, 12.0, 13.5]) {
  bpy.ops.mesh.primitive_cube_add({location: [x, 0, 0.102], rotation: [0, 0, 0.78539816], scale: [0.034, 0.034, 0.018]});
  const ob = C.active_object;
  ob.name = 'BandStud_' + x;
  const m = ob.modifiers.new('Bevel', 'BEVEL');
  m.width = 0.006;
  m.segments = 2;
  ob.data.materials.append(bronze);
  addSphere('BandRivet_' + x, [x, 0, 0.116], 0.012, bronzeHi, [1, 1, 0.55], [0, 0, 0], true);
}

for (const side of [-1, 1]) {
  const ex = side * 17.12;
  addBox('EndCap_' + side, [ex, 0, 0.092], [0.030, 0.238, 0.030], bronze, 0.010, [0, 0, 0]);
  addBox('EndCapInner_' + side, [ex - side * 0.035, 0, 0.100], [0.014, 0.20, 0.023], darkIron, 0.006, [0, 0, 0]);
  for (let k = 0; k < 4; k++) {
    const yy = -0.15 + k * 0.10;
    addSphere('EndRivet_' + side + '_' + k, [ex, yy, 0.124], 0.015, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
  }
}

const mx = -16.90;
addBox('CrestPlateA', [mx, 0, 0.086], [0.145, 0.145, 0.022], bronze, 0.012, [0, 0, 0.78539816]);
addBox('CrestPlateB', [mx, 0, 0.102], [0.122, 0.122, 0.018], blackIron, 0.010, [0, 0, 0.78539816]);
addTorus('CrestRing', [mx, 0, 0.118], 0.155, 0.017, bronzeHi);
for (let k = 0; k < 4; k++) {
  const a = k * Math.PI / 2 + Math.PI / 4;
  addSphere('CrestStud_' + k, [mx + Math.cos(a) * 0.175, Math.sin(a) * 0.16, 0.125], 0.017, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
}

const px = 0.0;
const pz = 0.02;
addBox('PlaqueBronzeBack', [px, 0, 0.030], [1.40, 0.236, 0.028], bronze, 0.014, [0, 0, 0]);
addBox('PlaqueBronzeTipL', [px - 1.38, 0, 0.032], [0.18, 0.18, 0.028], bronze, 0.014, [0, 0, 0.78539816]);
addBox('PlaqueBronzeTipR', [px + 1.38, 0, 0.032], [0.18, 0.18, 0.028], bronze, 0.014, [0, 0, 0.78539816]);
addBox('PlaqueBody', [px, 0, 0.072], [1.375, 0.214, 0.036], darkIron, 0.016, [0, 0, 0]);
addBox('PlaqueTipL', [px - 1.375, 0, 0.074], [0.155, 0.155, 0.036], darkIron, 0.016, [0, 0, 0.78539816]);
addBox('PlaqueTipR', [px + 1.375, 0, 0.074], [0.155, 0.155, 0.036], darkIron, 0.016, [0, 0, 0.78539816]);
addBox('PlaqueInner', [px, 0, 0.096], [1.19, 0.187, 0.020], panelStone, 0.014, [0, 0, 0]);
addBox('PlaqueRailTop', [px, 0.205, 0.118], [1.20, 0.011, 0.024], bronze, 0.006, [0, 0, 0]);
addBox('PlaqueRailBot', [px, -0.205, 0.118], [1.20, 0.011, 0.024], bronze, 0.006, [0, 0, 0]);
for (const side of [-1, 1]) {
  addBarXY('PlaqueCornerT_' + side, side * 1.29, 0.198, side * 1.43, 0.128, 0.013, 0.060, bronze, 0.007);
  addBarXY('PlaqueCornerB_' + side, side * 1.29, -0.198, side * 1.43, -0.128, 0.013, 0.060, bronze, 0.007);
  addTorus('PlaqueGemRing_' + side, [side * 1.115, 0, 0.118], 0.070, 0.018, bronzeHi);
  addSphere('PlaqueGem_' + side, [side * 1.115, 0, 0.132], 0.036, gemGlow, [1.0, 1.0, 0.55], [0, 0, 0], true);
  addBox('PlaqueSideFin_' + side, [side * 1.60, 0, 0.078], [0.22, 0.030, 0.032], darkIron, 0.010, [0, 0, 0]);
  addBox('PlaqueSideTip_' + side, [side * 1.87, 0, 0.078], [0.092, 0.092, 0.030], darkIron, 0.010, [0, 0, 0.78539816]);
  addBarXY('PlaqueWingTop_' + side, side * 1.55, 0.14, side * 1.80, 0.0, 0.011, 0.094, bronze, 0.005);
  addBarXY('PlaqueWingBot_' + side, side * 1.55, -0.14, side * 1.80, 0.0, 0.011, 0.094, bronze, 0.005);
  addSphere('PlaqueWingStud_' + side, [side * 1.80, 0, 0.115], 0.028, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
  addSphere('PlaqueRivetT_' + side, [side * 1.24, 0.198, 0.140], 0.016, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
  addSphere('PlaqueRivetB_' + side, [side * 1.24, -0.198, 0.140], 0.016, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
  addCone('PlaqueSpikeT_' + side, [side * 1.44, 0.20, 0.070], 0.055, 0.0, 0.16, bronze, [0, 0, side * 0.45], 4);
  addCone('PlaqueSpikeB_' + side, [side * 1.44, -0.20, 0.070], 0.055, 0.0, 0.16, bronze, [0, 0, side * 0.45 + Math.PI], 4);
}
for (let k = 0; k < 5; k++) {
  const xx = -0.9 + k * 0.45;
  if (Math.abs(xx) < 0.1) continue;
  addSphere('PlaqueRivetInner_' + k, [xx, 0.204, 0.139], 0.011, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
  addSphere('PlaqueRivetInnerB_' + k, [xx, -0.204, 0.139], 0.011, bronzeHi, [1, 1, 0.6], [0, 0, 0], true);
}

for (const [sx, sy] of [[-2.45, 0], [2.45, 0], [-8.8, 0], [8.8, 0]]) {
  addBox('RuneMedal_' + sx, [sx, sy, 0.095], [0.20, 0.20, 0.020], darkIron, 0.010, [0, 0, 0.78539816]);
  addBox('RuneMedalIn_' + sx, [sx, sy, 0.115], [0.14, 0.14, 0.018], blackIron, 0.008, [0, 0, 0.78539816]);
  addTorus('RuneMedalRing_' + sx, [sx, sy, 0.128], 0.105, 0.014, bronze);
  addSphere('RuneMedalGem_' + sx, [sx, sy, 0.135], 0.030, gemGlow, [1, 1, 0.55], [0, 0, 0], true);
}

function aimLight(name, loc, target, color, energy, size, sizey) {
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
aimLight('KeyStrip', [0, 0.9, 2.2], [0, 0, 0.1], [1.0, 0.68, 0.38], 260, 24, 0.7);
aimLight('CoolStrip', [0, -0.9, 2.4], [0, 0, 0.1], [0.25, 0.42, 0.78], 180, 24, 0.8);
aimLight('CenterWarm', [-5.0, 1.5, 4.0], [0, 0, 0.05], [1.0, 0.50, 0.24], 190, 4.0);
aimLight('RightCool', [8.0, -1.8, 4.5], [0, 0, 0.05], [0.24, 0.38, 0.72], 150, 4.0);
aimLight('PlaqueTop', [0.0, 0.8, 3.0], [0, 0, 0.1], [1.0, 0.64, 0.34], 65, 1.8);

const world = D.worlds.new('HudWorld');
scene.world = world;
world.use_nodes = true;
const wnt = world.node_tree;
wnt.nodes.clear();
const wout = wnt.nodes.new('ShaderNodeOutputWorld');
const wbg = wnt.nodes.new('ShaderNodeBackground');
wbg.inputs.get('Color').default_value = [0.012, 0.012, 0.016, 1];
wbg.inputs.get('Strength').default_value = 0.18;
wnt.links.new(wbg.outputs.get('Background'), wout.inputs.get('Surface'));

const cam = D.objects.new('HudCam', D.cameras.new('HudCam'));
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [0, 0, 6];
cam.rotation_euler = [0, 0, 0];
cam.data.type = 'ORTHO';
cam.data.ortho_scale = 34.4;

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_hud.blend'});
return {objects: D.objects.length};
