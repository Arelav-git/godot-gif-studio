#include <register_types.h>

#include "gdextension_interface.h"
#include "godot_cpp/core/defs.hpp"
#include "godot_cpp/godot.hpp"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/os.hpp"

#include <gif_player/2d.h>
#include <gif_thread_pool.h>

#include <iostream>

using namespace godot;

static GifThreadPool* gif_singleton = nullptr;

void initialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	if (gif_singleton) { std::cout << "\033[31m Singleton is already exists,register_types.cpp error call \033[0m" << std::endl; }
	else { gif_singleton = memnew(GifThreadPool(MAX(1,OS::get_singleton()->get_processor_count()))); }

	//res
	GDREGISTER_CLASS(GifPlayerData);
	
	//node
	GDREGISTER_CLASS(GifPlayer2D);


}



void uninitialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	if (gif_singleton == nullptr) { std::cout << "\033[31m Singleton not exists error \033[0m" << std::endl; }
	else { memdelete(gif_singleton); }
	
}

extern "C" {
	// Initialization.
	GDExtensionBool GDE_EXPORT example_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization* r_initialization) {
		godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

		init_obj.register_initializer(initialize_example_module);
		init_obj.register_terminator(uninitialize_example_module);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}