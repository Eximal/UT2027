# Run inside Unreal Editor: Tools > Execute Python Script
import math
import unreal

MAP_PATH = "/Game/Maps/DM_UT2027_Deck"
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"

def actor_sub():
    return unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

def spawn_box(location, scale, label, rotation=(0, 0, 0), mesh=None):
    actor = actor_sub().spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*location), unreal.Rotator(*rotation))
    if not actor:
        unreal.log_warning("Could not spawn " + label)
        return None
    actor.set_actor_label(label)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    comp = actor.get_component_by_class(unreal.StaticMeshComponent)
    if comp:
        comp.set_static_mesh(mesh or unreal.EditorAssetLibrary.load_asset(CUBE_PATH))
        comp.set_mobility(unreal.ComponentMobility.STATIC)
    return actor

def spawn_light(location, rgb, intensity, radius, label):
    light = actor_sub().spawn_actor_from_class(unreal.PointLight, unreal.Vector(*location), unreal.Rotator(0,0,0))
    if light:
        light.set_actor_label(label)
        comp = light.get_component_by_class(unreal.PointLightComponent)
        comp.set_editor_property("light_color", unreal.Color(rgb[0], rgb[1], rgb[2], 255))
        comp.set_editor_property("intensity", float(intensity))
        comp.set_editor_property("attenuation_radius", float(radius))
    return light

def build():
    level = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    mesh = unreal.EditorAssetLibrary.load_asset(CUBE_PATH)
    if not mesh:
        raise RuntimeError("Engine cube mesh not found.")
    level.new_level(MAP_PATH)
    with unreal.ScopedEditorTransaction("Generate UT2027 Arena"):
        spawn_box((0,0,-100), (65,65,2), "Arena_Floor", mesh=mesh)
        spawn_box((0,0,170), (15,15,2), "Center_Deck", mesh=mesh)
        for i, (x,y) in enumerate([(0,720),(0,-720),(720,0),(-720,0)]):
            spawn_box((x,y,210), (2.5,2.5,2.2), f"Center_Cover_{i+1}", mesh=mesh)
        ramps = [("Ramp_North",(0,1250,35),(5,9,0.35),(14,0,0)),("Ramp_South",(0,-1250,35),(5,9,0.35),(-14,0,0)),("Ramp_East",(1250,0,35),(9,5,0.35),(0,0,-14)),("Ramp_West",(-1250,0,35),(9,5,0.35),(0,0,14))]
        for name,loc,scale,rot in ramps: spawn_box(loc,scale,name,rot,mesh)
        for i,pos in enumerate([(2300,2300,450),(-2300,2300,450),(2300,-2300,450),(-2300,-2300,450)]): spawn_box(pos,(7,7,9),f"Corner_Tower_{i+1}",mesh=mesh)
        spawn_box((3150,0,700),(1,65,16),"Wall_East",mesh=mesh)
        spawn_box((-3150,0,700),(1,65,16),"Wall_West",mesh=mesh)
        spawn_box((0,3150,700),(65,1,16),"Wall_North",mesh=mesh)
        spawn_box((0,-3150,700),(65,1,16),"Wall_South",mesh=mesh)
        for i in range(8):
            a=2*math.pi*i/8+math.pi/8; x,y=math.cos(a)*1700,math.sin(a)*1700
            s=actor_sub().spawn_actor_from_class(unreal.PlayerStart,unreal.Vector(x,y,180),unreal.Rotator(0,math.degrees(math.atan2(-y,-x)),0))
            if s: s.set_actor_label(f"UT_Spawn_{i+1}")
        sky=actor_sub().spawn_actor_from_class(unreal.SkyAtmosphere,unreal.Vector(0,0,0),unreal.Rotator(0,0,0))
        if sky: sky.set_actor_label("Arena_SkyAtmosphere")
        sun=actor_sub().spawn_actor_from_class(unreal.DirectionalLight,unreal.Vector(0,0,1800),unreal.Rotator(-35,25,0))
        if sun:
            sun.set_actor_label("Arena_MoonLight"); c=sun.get_component_by_class(unreal.DirectionalLightComponent)
            c.set_editor_property("intensity",2.0); c.set_editor_property("light_color",unreal.Color(115,150,255,255))
        spawn_light((0,0,650),(0,220,255),90000,2600,"Center_Cyan_Light")
        spawn_light((2300,2300,900),(255,95,20),65000,1800,"Tower_Orange_1")
        spawn_light((-2300,-2300,900),(255,95,20),65000,1800,"Tower_Orange_2")
        spawn_light((-2300,2300,900),(0,180,255),65000,1800,"Tower_Cyan_1")
        spawn_light((2300,-2300,900),(0,180,255),65000,1800,"Tower_Cyan_2")
    unreal.log("UT2027 arena generated. Save the level with Ctrl+S.")

build()
