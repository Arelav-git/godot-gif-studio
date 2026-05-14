
## Gif studio
If you want to rebuild the extension source code yourself, please refer to the [official Godot GDExtension documentation.](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_cpp_example.html).  

## Gif Studio for Godot
Gif Studio is a powerful GDExtension for Godot Engine that allows you to seamlessly load, edit, play, and export GIF animations directly within the engine.  
Supported platforms:  
Windows x64 ✅  
Windows arm64 ⚠️ (not tested)  
Linux x64 ✅  
Android arm64 ✅  
## Features  
Load & Play: Easily import GIF files and play them in your scenes.  
In-Engine Editing: Modify your GIFs using Godot UI.  
High Performance: Built as a GDExtension for optimal speed and efficiency.  
Export Ready: Save your creations or modified frames back to GIF format.  
## ⚡ Performance
__Decodes a 90MB GIF in just ~240ms.__
[__GifPlayer2D__](#GifPlayer2D_jump) ~7% faster than [AnimatedSprite2D](https://docs.godotengine.org/en/stable/classes/class_animatedsprite2d.html).  

## 🛡 Protection   
Full crash protection is implemented when attempting to load corrupted or invalid GIF files.

## ⚠️ Known Issues  
Currently, there is no support for __Interlaced__ GIF.
## Installation
1. Download the addons folder from this repository.  
2. Move the addons folder into your project's root directory.  
3. That's it! Since this is a GDExtension, it works out of the box - no need to manually enable it in the Plugin settings.

## How it works
Gif Studio uses two main components to handle animations:  

[__GifPlayerData__](#GifPlayerData_jump) : The core engine. Use this to load, edit, and export GIF files. It acts as a data container for your animation.  

[__GifPlayer2D__](#GifPlayer2D_jump) : The visual component. It features a [__GifPlayerData__](#GifPlayerData_jump) property - simply plug your resource into the node to play and display the GIF in your scene.  

Getting Started (Video Tutorial)  
https://github.com/user-attachments/assets/7578d0f9-b7ae-426e-bd3b-badd745af3f4  

## Usage Recommendations
Store the original .gif in the project and load it once using the [load_gif_from_path](#load_gif_from_path_jump)(res://my_gif.gif) method.  

## Custom Player Example (GDScript)  
If you need a custom implementation (e.g., for UI or specific logic), you can easily use [__GifPlayerData__](#GifPlayerData_jump) manually. Here is a basic example of how to draw and animate a GIF using [**_draw()**](https://docs.godotengine.org/en/stable/classes/class_canvasitem.html#class-canvasitem-private-method-draw): 
```gdscript
extends Node2D

@export var frame : int = 0 : set = set_frame
@export var data : GifPlayerData 

var time : float = 0

func set_frame(new_frame : int) -> void :
	frame = new_frame
	queue_redraw()

func _draw() -> void:
	if !data : return
	var texture : ImageTexture = data.get_active_image(frame)
	if !texture : return
	draw_texture(texture,Vector2.ZERO)

func _process(delta: float) -> void:
	if !data : return
	time += delta
	var gif_delta : float = data.get_frame_delta_float(frame)
	if time < gif_delta : return
	var local_frame : int = frame
	while time >= gif_delta:
		time -= gif_delta
		local_frame += 1
		local_frame = data.wrapi_valid_frame(local_frame)
		gif_delta = data.get_frame_delta_float(local_frame)
	frame = local_frame
```
## <a id="GifPlayerData_jump"></a> GifPlayerData 
__Inherits__: [Resource](https://docs.godotengine.org/en/stable/classes/class_resource.html#class-resource)__<__[RefCounted](https://docs.godotengine.org/en/stable/classes/class_refcounted.html#class-refcounted)__<__[Object](https://docs.godotengine.org/en/stable/classes/class_object.html#class-object)  
A specialized resource for managing, processing, and exporting GIF animations. [GifPlayerData](#GifPlayerData_jump) handles the low-level logic of GIF decoding and encoding, providing frame manipulation and baking frames.
### Description
[__GifPlayerData__](#GifPlayerData_jump) is the central component for GIF operations within the engine. It handles all GIF data,supports fast decoding (e.g., 90MB in ~240ms), frame-by-frame editing via the Godot Inspector, and exporting animations back to the .gif format.
### Editor buttons
| name  | description  |
| -----         |:-:   | 
Load | Call [load_gif_from_path](#load_gif_from_path) method with popup [EditorFileDialog](https://docs.godotengine.org/en/stable/classes/class_editorfiledialog.html#class-editorfiledialog).
Save as .gif | Call [save_as_gif](#save_as_gif) method with popup [EditorFileDialog](https://docs.godotengine.org/en/stable/classes/class_editorfiledialog.html#class-editorfiledialog).
Rebake | Call [bake_images](#bake_images_jump) method.


### Properties
| type  | name  |
| -----         |:-:   | 
[Mode](#Mode_jump)      | [mode](#mode_jump)     
[ImageCompressMode](#ImageCompressMode_jump)   | [bake_compress](#bake_compress_jump) 
[BakeMode](#BakeMode_jump) | [bake_mode](#bake_mode_jump)
[Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i) | [full_size](#full_size_jump) 
[Color](https://docs.godotengine.org/en/stable/classes/class_color.html) | [background_color](#background_color_jump)
[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] | [baked_image](#baked_image_jump)
[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] | [source_image](#source_image_jump)
[PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array) | [position](#position_jump)
[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)] | [transparent_color](#transparent_color_jump)
[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)] | [transparent_color_flag](#transparent_color_flag_jump)
[PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray) | [disposal](#disposal_jump)
[PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array) | [delta](#delta_jump)

### Methods
| return type  | method  | 
| -----         |:-:   |
void | [load_gif_from_buffer](#load_gif_from_buffer_jump)(buffer: [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray), compress_mode: [ImageCompressMode](#ImageCompressMode_jump) = 2)
void | [load_gif_from_path](#load_gif_from_path_jump)(path: [String](https://docs.godotengine.org/en/stable/classes/class_string.html#string), compress_mode: [ImageCompressMode](#ImageCompressMode_jump) = 2)
void | [bake_images](#bake_images_jump)()
void | [save_as_gif](#save_as_gif_jump)(full_path : [String](https://docs.godotengine.org/en/stable/classes/class_string.html#string) = "res://MyGif.gif")
[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) | [get_active_image](#get_active_image_jump)(frame_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) | [get_frames_count](#get_frames_count_jump)() const
[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) | [wrapi_valid_frame](#wrapi_valid_frame_jump)(frame: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) | [get_frame_delta](#get_frame_delta_jump)(delta_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) |[get_frame_delta_float](#get_frame_delta_float_jump)(delta_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) | [get_frame_disposal](#get_frame_disposal_jump)(disposal_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) | [get_frame_position](#get_frame_position_jump)(position_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[Color](https://docs.godotengine.org/en/stable/classes/class_color.html) |[get_frame_transparent_color](#get_frame_transparent_color_jump)(transparent_color_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) | [get_frame_transparent_color_flag](#get_frame_transparent_color_flag_jump)(transparent_color_flag_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) | [get_frame_source](#get_frame_source_jump)(source_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const
[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) | [get_frame_baked](#get_frame_baked_jump)(image_index: [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const


### Signals
__source_image_changed()__  
- Emitted when the [source_image](#source_image_jump) changes.

__rebaked()__
- Emitted after [bake_images](#bake_images_jump) method.
### Enumerations

enum <a id="ImageCompressMode_jump"></a> __ImageCompressMode__

[ImageCompressMode](#ImageCompressMode_jump) None = 0  
Not use compression.  

[ImageCompressMode](#ImageCompressMode_jump) S3TC = 1  
Use S3TC compression.

[ImageCompressMode](#ImageCompressMode_jump) ETC = 2  
Use ETC compression.

[ImageCompressMode](#ImageCompressMode_jump) ETC2 = 3  
Use ETC2 compression.

[ImageCompressMode](#ImageCompressMode_jump) BPTC = 4  
Use BPTC compression.

[ImageCompressMode](#ImageCompressMode_jump) ASTC_4X4 = 5  
Use ASTC_4X4 compression.

[ImageCompressMode](#ImageCompressMode_jump) ASTC_8X8 = 6  
Use ASTC_8X8 compression.

enum <a id="Mode_jump"></a> __Mode__

[Mode](#Mode_jump) Source = 0

[Mode](#Mode_jump) Baker = 1

enum <a id="BakeMode_jump"></a> __BakeMode__

[BakeMode](#BakeMode_jump) Save = 0  
[baked_image](#baked_image_jump) saved within the resource file.  
__NOTE__: In current versions of Godot this may cause performance issues when working with large files (a 90 MB GIF can weigh ~1 GB when decoded), this option is added __for the future__.

[BakeMode](#BakeMode_jump) GenerateOnStart = 1  
Reduces the resource file size on disk by not storing the baked data.

### Property Descriptions

[PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array) __delta__<a id="delta_jump"></a>

- void set_delta(value: [PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array))
- [PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array) get_delta()  

An array containing the delay time for each individual frame.  
Values are stored in __GIF delay units__, where __100 units = 1 second__ .  

[Mode](#Mode_jump) __mode__ <a id="mode_jump"></a>
- void set_mode(value: [Mode](#Mode_jump))
- [Mode](#Mode_jump) get_mode()  

Dynamically hides or shows properties relevant to the selected mode.  

[ImageCompressMode](#ImageCompressMode_jump) __bake_compress__ <a id="bake_compress_jump"></a>

- void set_bake_compress(value: [ImageCompressMode](#ImageCompressMode_jump))
- [ImageCompressMode](#ImageCompressMode_jump) get_bake_compress()  

Determines the compression algorithm applied to the generated images during the [bake_images()]() process.

[BakeMode](#BakeMode_jump) __bake_mode__ <a id="bake_mode_jump"></a>

- void set_bake_mode(value: [BakeMode](#BakeMode_jump))
- [BakeMode](#BakeMode_jump) get_bake_mode()  

Determines the lifecycle of the baked textures.

[Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i) __full_size__ <a id="full_size_jump"></a>
- void set_full_size(value: [Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i))
- [Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i) get_full_size()  

The logical canvas size of the GIF.  

[PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array) __position__ <a id="position_jump"></a>
- void set_position(value: [PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array))
- [PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array) get_position()  

An array storing the position for frame.  

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)] __transparent_color_flag__ <a id="transparent_color_flag_jump"></a>
- void set_transparent_color_flag(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)])
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)] get_transparent_color_flag()  

Is frame has [transparent_color](#transparent_color_jump).  

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)] __transparent_color__ <a id="transparent_color_jump"></a>
- void set_transparent_color(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)])
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)] get_transparent_color()  

Transparent color for frame.  

[Color](https://docs.godotengine.org/en/stable/classes/class_color.html) __background_color__ <a id="background_color_jump"></a>
- void set_background_color(value: [Color](https://docs.godotengine.org/en/stable/classes/class_color.html))
- [Color](https://docs.godotengine.org/en/stable/classes/class_color.html) get_background_color()

The background color of the GIF.

[PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray) __disposal__ <a id="disposal_jump"></a>
- void set_disposal(value: [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray))
- [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray) get_disposal()

Disposal is frame cleaning method.  
0 - Disposal method not specified.  
1 - draw the next image on top of the current one.  
2 - canvas should be restored to the [background_color]().  
3 - should restore the canvas to its previous state before the current image was drawn.  

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] __baked_image__ <a id="baked_image_jump"></a>
- void set_baked_image(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)])
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] get_baked_image()

The array of textures generated by the [bake_images](#bake_images_jump) method.

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] __source_image__ <a id="source_image_jump"></a>
- void set_source_image(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)])  
if [mode](#mode_jump) is Baker and [bake_mode](#bake_mode_jump) is GenerateOnStart and [baked_image](#baked_image_jump) is empty call [bake_images](#bake_images_jump) method.  
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] get_source_image()

The array of original frames, loaded directly from the GIF file.

### Method Descriptions

void __load_gif_from_buffer__(buffer: [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray), compress_mode: [ImageCompressMode](#ImageCompressMode_jump) = 2)<a id="load_gif_from_buffer_jump"></a>

Decode .gif into current [__GifPlayerData__](#GifPlayerData_jump) resource fields.  
__Array Optimization:__  
To save memory, arrays [disposal](#disposal_jump), [position](#position_jump),[transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump), [delta](#delta_jump) are truncated. If trailing elements are identical, they are removed. If an index is out of bounds during playback, the last available element in the array is used for all subsequent frames.
Example: [0, 2, 0, 0, 0, 0] becomes [0, 2, 0].

void __load_gif_from_path__(path: [String](https://docs.godotengine.org/en/stable/classes/class_string.html#string), compress_mode: [ImageCompressMode](#ImageCompressMode_jump) = 2)<a id="load_gif_from_path_jump"></a>  

Prepare buffer than call [load_gif_from_buffer](#load_gif_from_buffer_jump).

void __save_as_gif__(full_path : [String](https://docs.godotengine.org/en/stable/classes/class_string.html#string) = "res://MyGif.gif")<a id="save_as_gif_jump"></a>

Encode and saves a [__GifPlayerData__](#GifPlayerData_jump) resource to disk to the given path as .gif file.Reduce the palette to 255 colors per frame for accurate color reproduction.During the process using [source_image](#source_image_jump) or [baked_image](#baked_image_jump),[full_size](#full_size_jump), [position](#position_jump), [disposal](#disposal_jump), [background_color](#background_color_jump), [transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump),[mode](#mode_jump).  

__Note:__ Even if a property is not currently visible in the editor, its values are still used during process to ensure the resulting file maintains correct frame behavior.  

__Important compatibility note__: Support for the [disposal](#disposal_jump) and [delta](#delta_jump) depends on the specific viewer.
In particular, the mobile version of Telegram (unlike the desktop version) has specific processing algorithms: it can ignore the dynamic delay between frames and incorrectly overlay delta changes, leading to visual bugs.  
General compatibility recommendations: use disposal = 0 and delta = 10 when encoding.

void __bake_images__() <a id="bake_images_jump"></a>  

Generates an [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) array for [baked_image](#baked_image_jump) by processing the raw [source_image](#source_image_jump) frames.During the process using [source_image](#source_image_jump),[full_size](#full_size_jump), [position](#position_jump), [disposal](#disposal_jump), [background_color](#background_color_jump), [transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump).

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __wrapi_valid_frame__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): frame) const  <a id="wrapi_valid_frame_jump"></a>

Wraps the frame value between 0 and the __array size__ (exclusive). The __array size__ depend on the current [mode](#mode_jump).

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __get_frames_count__() const  <a id="get_frames_count_jump"></a>  

Returns the count from [source_image](#source_image_jump) or [baked_image](#baked_image_jump) depending on the current [mode](#mode_jump).

[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) __get_active_image__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): __image_index__) const   <a id="get_active_image_jump"></a>

Returns the [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) from [source_image](#source_image_jump) if [mode](#mode_jump) is Source otherwise from [baked_image](#baked_image_jump).The __image_index__ is clamped to the array size.Returns __null__ if the __array__ is empty.

[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) __get_frame_source__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): __source_index__) const  <a id="get_frame_source_jump"></a>

Returns the [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) from [source_image](#source_image_jump) at the given __source_index__.The __source_index__ is clamped to the array size.Returns __null__ if [source_image](#source_image_jump) is empty .

[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) __get_frame_baked__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): __baked_index__) const   <a id="get_frame_baked_jump"></a>

Returns the [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) from [baked_image](#baked_image_jump) at the given __baked_index__.The __baked_index__ is clamped to the array size.Returns __null__ if [baked_image](#baked_image_jump) is empty .

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __get_frame_delta__(__delta_index__ : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const <a id="get_frame_delta_jump"></a>

Returns frame duration from [delta](#delta_jump) at the given __delta_index__ in __Gifs units__ (100 units = 1 second).If [delta](#delta_jump) is empty or frame duration is 0 returns 10.

[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) __get_frame_delta_float__(__delta_index__ : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const <a id="get_frame_delta_float_jump"></a>

Returns __Godot-friendly__ frame duration from [delta](#delta_jump) at the given __delta_index__.Optimized for direct use in Godot (seconds).If [delta](#delta_jump) is empty or frame duration < 0.01 returns 0.01.

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __get_frame_diposal__(__disposal_index__ : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const <a id="get_frame_diposal_jump"></a>

Returns frame clean-up method from [disposal](#disposal_jump).If [disposal](#disposal_jump) is emty returns 0.

[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) __get_frame_position__(__position_index__ : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2)) const <a id="get_frame_position_jump"></a>

Returns frame position from [position](#position_jump).If [position](#position_jump) is emty returns Vector2.ZERO.

[Color](https://docs.godotengine.org/en/stable/classes/class_color.html) __get_frame_transparent_color__(__transparent_color_index__ : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2)) const <a id="get_frame_transparent_color_jump"></a>

Returns frame transparent color from [frame_transparent_color](#frame_transparent_color_jump).If [frame_transparent_color](#frame_transparent_color_jump) is emty returns Color(0,0,0,0).

[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) __get_frame_transparent_color_flag__(__transparent_color_flag_index__ : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2)) const <a id="get_frame_transparent_color_flag_jump"></a>

Returns frame transparent flag from [frame_transparent_color_flag](#frame_transparent_color_flag_jump).If [frame_transparent_color_flag](#frame_transparent_color_flag_jump) is emty returns false.

## <a id="GifPlayer2D_jump"></a> GifPlayer2D 
__Inherits__: [Node2D](https://docs.godotengine.org/en/stable/classes/class_node2d.html#class-node2d)__<__[CanvasItem](https://docs.godotengine.org/en/stable/classes/class_canvasitem.html#class-canvasitem)__<__[Node](https://docs.godotengine.org/en/stable/classes/class_node.html#class-node)__<__[Object](https://docs.godotengine.org/en/stable/classes/class_object.html#class-object)  
A specialized node for displaying and controlling GIF animations in a 2D environment. [GifPlayer2D](#GifPlayer2D_jump) acts as the visual component for [GifPlayerData](#GifPlayerData_jump).
### Description
[GifPlayer2D](#GifPlayer2D_jump) is the visual component for GIF integration. 

### Properties
| type  | name  |
| -----         |:-:   | 
[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) | [play](#play_jump)
[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) | [frame](#frame_jump)
[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) | [speed_scale](#speed_scale_jump)
[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) | [centered](#centered_jump)
[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) | [offset](#offset_jump)
[GifPlayerData](#GifPlayerData_jump) | [gif_player_data](#gif_player_data_jump)

### Signals  
__frame_changed()__  
 - Emitted when [frame](#frame_jump) changes.


### Property Descriptions

[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) __play__ <a id="play_jump"></a>

- void set_play(value : [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool))
- [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) get_play()

If true, the animation is playing.

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __frame__ <a id="frame_jump"></a>  

- void set_frame(frame : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int))
- [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) get_frame()

Index of the currently displayed animation frame.

[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) __speed_scale__ <a id="speed_scale_jump"></a>  

- void set_speed_scale(speed_scale : [float](https://docs.godotengine.org/en/stable/classes/class_float.html#float))
- [float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) get_speed_scale()

The speed multiplier for animation playback. A value of 1.0 is normal speed,negative values cause the animation to play in reverse.

[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) __centered__ <a id="centered_jump"></a> 

- void set_centered(value : [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool))
- [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) get_centered()

If true, texture will be centered.

[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) __offset__ <a id="offset_jump"></a> 

- void set_offset(new_offset : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2))
- [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) get_offset()

The texture's drawing offset.

[GifPlayerData](#GifPlayerData_jump) __gif_player_data__ <a id="gif_player_data_jump"></a> 

- void set_gif_player_data(new_gif_player_data : [GifPlayerData](#GifPlayerData_jump))
- [GifPlayerData](#GifPlayerData_jump) get_gif_player_data()

[GifPlayerData](#GifPlayerData_jump).

### Bad & good
very bad:
```gdscript
var my_var : Vector2 = position[my_index]
```
bad:
```gdscript
var my_var : Vector2 = position[ clamp(my_index, 0, position.size() - 1) ]
```
ok but bad:
```gdscript
var my_var : Vector2 = Vector2.ZERO
if position.size() > 0:
  my_var = position[ clamp(my_index, 0, position.size() - 1) ]
```
good:
```gdscript
var my_var : Vector2 = get_frame_position(my_index)
```
the same applies to arrays [delta](#delta_jump), [position](#position_jump), [disposal](#disposal_jump), [transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump).