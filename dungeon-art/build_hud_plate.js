const scene = C.scene;
scene.render.engine = 'CYCLES';
scene.cycles.samples = 96;
scene.cycles.use_denoising = true;
scene.cycles.device = 'GPU';
scene.render.resolution_x = 584;
scene.render.resolution_y = 136;
scene.render.resolution_percentage = 100;
scene.render.image_settings.file_format = 'PNG';
scene.render.image_settings.color_mode = 'RGBA';
scene.render.film_transparent = true;
scene.view_settings.look = 'AgX - Medium High Contrast';
scene.view_settings.exposure = -0.15;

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
  n.inputs.get('Scale').default_value = 20.0;
  n.inputs.get('Detail').default_value = 8.0;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c.outputs.get('Object'), n.inputs.get('Vector'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.012;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  const n2 = nt.nodes.new('ShaderNodeTexNoise');
  n2.inputs.get('Scale').default_value = 5.0;
  n2.inputs.get('Detail').default_value = 5.0;
  const cm = nt.nodes.new('ShaderNodeMix');
  cm.data_type = 'RGBA';
  cm.blend_type = 'MIX';
  cm.inputs.get('Factor').default_value = 0.5;
  cm.inputs.get('A').default_value = [base[0], base[1], base[2], 1];
  cm.inputs.get('B').default_value = [base[0]*1.8 + 0.004, base[1]*1.75 + 0.003, base[2]*1.7 + 0.002, 1];
  nt.links.new(n2.outputs.get('Fac'), cm.inputs.get('Factor'));
  nt.links.new(cm.outputs.get('Result'), bsdf.inputs.get('Base Color'));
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
  bsdf.inputs.get('Metallic').default_value = 0.18;
  bsdf.inputs.get('Roughness').default_value = rough;
  const n = nt.nodes.new('ShaderNodeTexNoise');
  n.inputs.get('Scale').default_value = 14.0;
  n.inputs.get('Detail').default_value = 9.0;
  const c = nt.nodes.new('ShaderNodeTexCoord');
  nt.links.new(c.outputs.get('Object'), n.inputs.get('Vector'));
  const ramp = nt.nodes.new('ShaderNodeValToRGB');
  ramp.color_ramp.elements[0].position = 0.3;
  ramp.color_ramp.elements[0].color = [base[0]*0.35, base[1]*0.35, base[2]*0.35, 1];
  ramp.color_ramp.elements[1].position = 0.76;
  ramp.color_ramp.elements[1].color = [base[0], base[1], base[2], 1];
  nt.links.new(n.outputs.get('Fac'), ramp.inputs.get('Fac'));
  nt.links.new(ramp.outputs.get('Color'), bsdf.inputs.get('Base Color'));
  const b = nt.nodes.new('ShaderNodeBump');
  b.inputs.get('Strength').default_value = bump;
  b.inputs.get('Distance').default_value = 0.012;
  nt.links.new(n.outputs.get('Fac'), b.inputs.get('Height'));
  nt.links.new(b.outputs.get('Normal'), bsdf.inputs.get('Normal'));
  nt.links.new(bsdf.outputs.get('BSDF'), out.inputs.get('Surface'));
  return m;
}
const bronze = metalMat('PlateBronze', [0.17, 0.105, 0.05], 0.44, 0.38);
const bronzeHi = metalMat('PlateBronzeHi', [0.27, 0.17, 0.08], 0.38, 0.30);
const iron = metalMat('PlateIron', [0.030, 0.029, 0.029], 0.56, 0.50);
const panel = stoneMat('PlatePanel', [0.022, 0.019, 0.019], 0.78, 0.55);

function addBox(name, loc, half, mat, bevel, segs, rot) {
  bpy.ops.mesh.primitive_cube_add({location: loc, rotation: rot || [0, 0, 0], scale: half});
  const ob = C.active_object;
  ob.name = name;
  if (bevel && bevel > 0) {
    const m = ob.modifiers.new('Bevel', 'BEVEL');
    m.width = bevel;
    m.segments = segs || 1;
    m.limit_method = 'ANGLE';
  }
  if (mat) ob.data.materials.append(mat);
  return ob;
}
function addSphere(name, loc, radius, mat, scale) {
  bpy.ops.mesh.primitive_ico_sphere_add({subdivisions: 3, radius: radius, location: loc});
  const ob = C.active_object;
  ob.name = name;
  if (scale) ob.scale = scale;
  ob.data.shade_smooth();
  if (mat) ob.data.materials.append(mat);
  return ob;
}
addBox('PlateBronze', [0, 0, 0.035], [2.90, 0.63, 0.035], bronze, 0.11, 1);
addBox('PlateBody', [0, 0, 0.078], [2.84, 0.57, 0.036], iron, 0.08, 1);
addBox('PlatePanel', [0, 0, 0.118], [2.62, 0.39, 0.020], panel, 0.07, 1);
addBox('PlateTopRail', [0, 0.475, 0.128], [2.62, 0.045, 0.032], iron, 0.020, 2);
addBox('PlateBotRail', [0, -0.475, 0.128], [2.62, 0.045, 0.032], iron, 0.020, 2);
addBox('PlateTopLine', [0, 0.43, 0.145], [2.40, 0.012, 0.012], bronze, 0.006, 2);
addBox('PlateBotLine', [0, -0.43, 0.145], [2.40, 0.012, 0.012], bronze, 0.006, 2);
for (const sx of [-1, 1]) {
  addBox('PlateCornerT' + sx, [sx * 2.72, 0.48, 0.145], [0.11, 0.11, 0.036], bronze, 0.026, 2, [0, 0, 0.78539816]);
  addBox('PlateCornerB' + sx, [sx * 2.72, -0.48, 0.145], [0.11, 0.11, 0.036], bronze, 0.026, 2, [0, 0, 0.78539816]);
  addSphere('PlateCornerRivetT' + sx, [sx * 2.72, 0.48, 0.19], 0.038, bronzeHi, [1, 1, 0.55]);
  addSphere('PlateCornerRivetB' + sx, [sx * 2.72, -0.48, 0.19], 0.038, bronzeHi, [1, 1, 0.55]);
  addBox('PlateSideBar' + sx, [sx * 2.70, 0, 0.13], [0.04, 0.32, 0.030], bronze, 0.014, 2);
  addSphere('PlateSideStud' + sx, [sx * 2.70, 0, 0.168], 0.036, bronzeHi, [1, 1, 0.55]);
  addSphere('PlateSideGem' + sx, [sx * 2.38, 0, 0.158], 0.028, bronzeHi, [1, 1, 0.55]);
}
for (let i = 0; i < 9; i++) {
  const x = -2.2 + i * 0.55;
  if (Math.abs(x) < 0.2) continue;
  addSphere('PlateRivetT' + i, [x, 0.475, 0.156], 0.022, bronzeHi, [1, 1, 0.55]);
  addSphere('PlateRivetB' + i, [x, -0.475, 0.156], 0.022, bronzeHi, [1, 1, 0.55]);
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
aimLight('KeyStrip', [0, 0.8, 2.4], [0, 0, 0.1], [1.0, 0.68, 0.38], 90, 7.0, 0.6);
aimLight('CoolStrip', [0, -0.8, 2.4], [0, 0, 0.1], [0.25, 0.42, 0.78], 65, 7.0, 0.7);
aimLight('Top', [0, 0, 4.0], [0, 0, 0.1], [1.0, 0.78, 0.52], 45, 1.5);

const world = D.worlds.new('PlateWorld');
scene.world = world;
world.use_nodes = true;
const wn = world.node_tree;
wn.nodes.clear();
const wo = wn.nodes.new('ShaderNodeOutputWorld');
const wb = wn.nodes.new('ShaderNodeBackground');
wb.inputs.get('Color').default_value = [0.012, 0.012, 0.016, 1];
wb.inputs.get('Strength').default_value = 0.20;
wn.links.new(wb.outputs.get('Background'), wo.inputs.get('Surface'));

const cam = D.objects.new('PlateCam', D.cameras.new('PlateCam'));
scene.collection.objects.link(cam);
scene.camera = cam;
cam.location = [0, 0, 5];
cam.rotation_euler = [0, 0, 0];
cam.data.type = 'ORTHO';
cam.data.ortho_scale = 5.84;

await ba.session.save({path: '/mnt/nvme/git/personal/blood-apps/dungeon-art/dungeon_hud_plate.blend'});
return {objects: D.objects.length};
