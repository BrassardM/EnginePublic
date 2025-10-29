bl_info = {
    "name": "Create Shadow",
    "blender": (2, 80, 0),
    "category": "Object",
}

import bpy
import mathutils
import math
from mathutils import *


class ShadowGen(bpy.types.Operator):
    """Gen Shadow"""      # Use this as a tooltip for menu items and buttons.
    bl_idname = "object.gen_shadow"        # Unique identifier for buttons and menu items to reference.
    bl_label = "Gen Shadow"         # Display name in the interface.
    bl_options = {'REGISTER', 'UNDO'}  # Enable undo for the operator.

    def execute(self, context):        # execute() is called when running the operator.
        obj = bpy.context.object  
        multx = 0.35
        multz = 0.35

        shadowlevel = 0.0 



        for vert in obj.data.vertices : 
            vert.co.x = vert.co.x - multx * (vert.co.y - shadowlevel)
            vert.co.z = vert.co.z - multz * (vert.co.y - shadowlevel)
            vert.co.y = shadowlevel
        return {'FINISHED'}            # Lets Blender know the operator finished successfully.

def menu_func(self, context):
    self.layout.operator(ShadowGen.bl_idname)

def register():
    bpy.utils.register_class(ShadowGen)
    bpy.types.VIEW3D_MT_object.append(menu_func)  # Adds the new operator to an existing menu.

def unregister():
    bpy.utils.unregister_class(ShadowGen)


# This allows you to run the script directly from Blender's Text editor
# to test the add-on without having to install it.
if __name__ == "__main__":
    register()