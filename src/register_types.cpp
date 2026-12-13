#include "nothing.h"
#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void start_nothing(ModuleInitializationLevel levl) {
	if (levl == MODULE_INITIALIZATION_LEVEL_SCENE) {
		GDREGISTER_CLASS(Nothing);
	}
}

void stop_nothing(ModuleInitializationLevel levl) {}

extern "C" GDExtensionBool GDE_EXPORT nothing_init(GDExtensionInterfaceGetProcAddress get_adress, GDExtensionClassLibraryPtr libary, GDExtensionInitialization *init) {
	GDExtensionBinding::InitObject obj(get_adress, libary, init);
	obj.register_initializer(start_nothing);
	obj.register_terminator(stop_nothing);
	obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
	return obj.init();
}
