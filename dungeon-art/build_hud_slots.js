const scene = C.scene;
scene.render.engine = 'CYCLES';
scene.cycles.samples = 96;
scene.cycles.use_denoising = true;
scene.cycles.device = 'GPU';
scene.render.resolution_x = 128;
scene.render.resolution_y = 128;
scene.render.resolution_percentage = 100;
scene.render.image_settings.file_format = 'PNG';
scene.render.image_settings.color_mode = 'RGBA';
scene.render.film_transparent = true;
scene.view_settings.look = 'AgX - Medium High Contrast';
scene.view_settings.exposure = -0.1;

function metalMat(name, base, rough, bump) {
  const m = D.materials.new(name);
  m.use_nodes = true;
  const nt = m.node_tree;
  nt.nodes.clear();
  const out = nt.nodes.new('ShaderNodeOutputMaterial');
  const bsdf = nt.nodes.new('ShaderNodeBsdfPrincipled');
  bsdf.inputs.get('Metallic').default_value = 0.92;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 22.0;
  n.inputs.get('Detail').default_value = 8.0;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [base[0]*0.55, base[1]*0.55, base[2]*0.55, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [base[0], base[1], base[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.01;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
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
  bsdf.inputs.get('Metallic').default_value = 0.15;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 16.0;
  n.inputs.get('Detail').default_value = 9.0;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.28;
  ramp.color_ramp.elements[0].color = [base[0]*0.35, base[1]*0.35, base[2]*0.35, 1];
  ramp.color_ramp.elements[1].position = 0.78;
  ramp.color_ramp.elements[1].color = [base[0], base[1], base[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.01;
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
  bsdf.inputs.get('Base Color').default_value = [col[0]*0.22, col[1]*0.22, col[2]*0.22, 1];
  bsdf.inputs.get('Roughness').default_value = 0.35;
  bsdf.inputs.get('Emission Color').default_value = [col[0], col[1], col[2], 1];
  bsdf.inputs.get('Emission Strength').default_value = strength;
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}

const bronze = metalMat('SlotBronze', [0.17, 0.105, 0.05], 0.42, 0.35);
const bronzeHi = metalMat('SlotBronzeHi', [0.28, 0.18, 0.085], 0.36, 0.28);
const iron = metalMat('SlotIron', [0.030, 0.029, 0.029], 0.56, 0.52);
const blackIron = metalMat('SlotBlackIron', [0.012, 0.012, 0.012], 0.58, 0.45);
const interior = stoneMat('SlotInterior', [0.022, 0.018, 0.017], 0.78, 0.55);
const ember = glowMat('SlotEmber', [1.0, 0.24, 0.045], 1.0);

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
function addSphere(name, loc, radius, mat, scale, smooth) {
  bpy.ops.mesh.primitive_ico_sphere_add({subdivisions: 3, radius: radius, location: loc});
  const ob = C.active_object;
  ob.name = name;
  if (scale) ob.scale = scale;
  if (smooth !== false) ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addTorus(name, loc, major, minor, mat) {
  bpy.ops.mesh.primitive_torus_add({major_radius: major, minor_radius: minor, major_segments: 36, minor_segments: 8, location: loc});
  const ob = C.active_object;
  ob.name = name;
  ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}

addBox('SlotBackRing', [0, 0, 0.035], [0.475, 0.475, 0.035], bronze, 0.045, [0, 0, 0]);
addBox('SlotBackNotch', [0, 0, 0.035], [0.47, 0.33, 0.030], bronze, 0.035, [0, 0, 0]);
addBox('SlotBackNotchV', [0, 0, 0.035], [0.33, 0.47, 0.030], bronze, 0.035, [0, 0, 0]);
addBox('SlotSlab', [0, 0, 0.078], [0.445, 0.445, 0.038], iron, 0.035, [0, 0, 0]);
addBox('SlotInner', [0, 0, 0.118], [0.285, 0.285, 0.022], interior, 0.028, [0, 0, 0]);
for (const side of [-1, 1]) {
  addBox('SlotFrameH_' + side, [0, side * 0.355, 0.142], [0.345, 0.055, 0.036], iron, 0.020, [0, 0, 0]);
  addBox('SlotFrameV_' + side, [side * 0.355, 0, 0.142], [0.055, 0.345, 0.036], iron, 0.020, [0, 0, 0]);
  addBox('SlotCornerB_' + side, [side * 0.385, 0.385 * side, 0.160], [0.105, 0.105, 0.042], bronze, 0.024, [0, 0, 0.78539816]);
  addBox('SlotCornerC_' + side, [side * 0.385, -0.385 * side, 0.160], [0.105, 0.105, 0.042], bronze, 0.024, [0, 0, 0.78539816]);
  addSphere('SlotRivet_' + side, [side * 0.385, 0.385 * side, 0.205], 0.038, bronzeHi, [1, 1, 0.55], true);
  addSphere('SlotRivetB_' + side, [side * 0.385, -0.385 * side, 0.205], 0.038, bronzeHi, [1, 1, 0.55], true);
}
addBox('SlotTopGem', [0, 0.355, 0.180], [0.06, 0.06, 0.022], ember, 0.012, [0, 0, 0.78539816]);
addBox('SlotBotGem', [0, -0.355, 0.180], [0.06, 0.06, 0.022], ember, 0.012, [0, 0, 0.78539816]);
for (const side of [-1, 1]) {
  addBox('SlotInnerEdge' + side, [side * 0.285, 0, 0.146], [0.018, 0.24, 0.020], bronze, 0.008, [0, 0, 0]);
  addBox('SlotInnerEdgeH' + side, [0, side * 0.285, 0.146], [0.24, 0.018, 0.020], bronze, 0.008, [0, 0, 0]);
}
for (let k = 0; k < 4; k++) {
  const a = k * Math.PI / 2 + Math.PI / 4;
  addSphere('SlotOuterStud_' + k, [Math.cos(a) * 0.445, Math.sin(a) * 0.445, 0.155], 0.022, bronzeHi, [1, 1, 0.6], true);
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
aimLight('Key', [-1.5, 1.4, 2.8], [0, 0, 0.1], [1.0, 0.68, 0.38], 180, 1.7);
aimLight('Cool', [1.4, -1.2, 2.4], [0, 0, 0.1], [0.28, 0.45, 0.80], 120, 1.8);
aimLight('Top', [0, 0, 3.5], [0, 0, 0.1], [1.0, 0.82, 0.60], 55, 0.8);

const world = D.worlds.new('SlotWorld');
scene.world = world;
world.use_nodes = true;
const wn = world.node_tree;
wn.nodes.clear();
const wo = wn.nodes.new('ShaderNodeOutputWorld');
const wb = wn.nodes.new('ShaderNodeBackground');
wb.inputs.get('Color').default_value = [0.012, 0.012, 0.016, 1];
wb.inputs.get('Strength').default_value = 0.20;
wn.links.new(wb.outputs.get('Background'), wo.inputs.get('Surface'));

const cam = D.objects.new('SlotCam', D.cameras.new('SlotCam'));
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [0, 0, 5];
cam.rotation_euler = [0, 0, 0];
cam.data.type = 'ORTHO';
cam.data.ortho_scale = 1.16;

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_hud_slot.blend'});
return {objects: D.objects.length};
