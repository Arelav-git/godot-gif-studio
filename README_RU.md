
## Gif studio
Если вы хотите самостоятельно пересобрать исходный код расширения используйте [официальную документацию Godot по GDExtension](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_cpp_example.html).  

## Gif Studio для Godot
Gif Studio — это мощное расширение GDExtension для Godot Engine, позволяющее легко загружать, редактировать, воспроизводить и экспортировать GIF-анимации непосредственно в движке.  
Поддерживаемые платформы:  
Windows x64 ✅  
Windows arm64 ⚠️ (не протестированно)  
Linux x64 ✅  
Android arm64 ✅  
## Возможности  
Загрузка и воспроизведение: Легко импортируйте GIF-файлы и воспроизводите их в своих сценах.  
Редактирование в движке: Изменяйте свои GIF-файлы с помощью интерфейса Godot.  
Высокая производительность: Создано как расширение GDExtension для оптимальной скорости и эффективности.  
Готовность к экспорту: Сохраняйте свои творения или измененные кадры обратно в формат GIF.
## ⚡ Производительность
__Декодирование 90MB GIF занимает ~240ms.__  
[__GifPlayer2D__](#GifPlayer2D_jump) быстрее,чем [AnimatedSprite2D](https://docs.godotengine.org/en/stable/classes/class_animatedsprite2d.html) ~7%.  

## 🛡 Защита   
Реализована полная защита от вылетов при попытке загрузки поврежденных или некорректных GIF-файлов.

## ⚠️ Известные проблемы  
На данный момент отсутствует поддержка __Interlaced__ GIF.
## Установка
1. Скачайте папку addons из этого репозитория.  
2. Переместите папку addons в корневой каталог вашего проекта.  
3. Всё! Поскольку это GDExtension, не нужно включать его вручную в настройках плагина.

## Как оно работает
Gif Studio  использует два основных компонента для обработки анимации:  

[__GifPlayerData__](#GifPlayerData_jump) : Основа.Используйте его для загрузки, редактирования и экспорта GIF-файлов. Он выступает в качестве декодированного контейнера данных для вашей анимации.  

[__GifPlayer2D__](#GifPlayer2D_jump) : Визуальный компонент. Он включает в себя [__GifPlayerData__](#GifPlayerData_jump),просто подключите свой ресурс к этому узлу, чтобы воспроизвести и отобразить GIF-файл в вашей сцене.  

Быстрый старт (Видеоинструкция)  
https://github.com/user-attachments/assets/7578d0f9-b7ae-426e-bd3b-badd745af3f4  

## Рекомендации по использованию

Хранить оригинальный .gif в проекте и загружать один раз с помощью метода [load_gif_from_path](#load_gif_from_path_jump)(res://my_gif.gif).

## Пример собственного плеера (GDScript)  
Если вам нужна кастомная реализация (например, для интерфейса или специфической логики), вы можете легко использовать [__GifPlayerData__](#GifPlayerData_jump) вручную. Вот базовый пример того, как отрисовать и анимировать GIF с помощью [**_draw()**](https://docs.godotengine.org/en/stable/classes/class_canvasitem.html#class-canvasitem-private-method-draw): 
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
__Наследует__: [Resource](https://docs.godotengine.org/en/stable/classes/class_resource.html#class-resource)__<__[RefCounted](https://docs.godotengine.org/en/stable/classes/class_refcounted.html#class-refcounted)__<__[Object](https://docs.godotengine.org/en/stable/classes/class_object.html#class-object)  
Специализированный ресурс для управления, обработки и экспорта GIF-анимаций. [GifPlayerData](#GifPlayerData_jump) берет на себя низкоуровневую логику декодирования и кодирования GIF, обеспечивая манипуляцию кадрами и их запекание.  
### Описание
[__GifPlayerData__](#GifPlayerData_jump) это центральный компонент для работы с GIF внутри движка. Он управляет всеми данными GIF, поддерживает быстрое декодирование (90 МБ примерно за 240 мс), редактирование каждого кадра через инспектор Godot и экспорт анимаций обратно в формат .gif.
### Editor buttons
| имя  | описание  |
| -----         |:-:   | 
Load | Вызывает метод [load_gif_from_path](#load_gif_from_path) с использованием всплывающего [EditorFileDialog](https://docs.godotengine.org/en/stable/classes/class_editorfiledialog.html#class-editorfiledialog).
Save as .gif | Вызывает метод [save_as_gif](#save_as_gif) с использованием всплывающего [EditorFileDialog](https://docs.godotengine.org/en/stable/classes/class_editorfiledialog.html#class-editorfiledialog).
Rebake | Вызывает метод [bake_images](#bake_images_jump).


### Свойства
| тип  | имя  |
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

### Методы
| return  | метод  | 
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


### Сигналы
__source_image_changed()__  
- Вызывается при изменении [source_image](#source_image_jump).

__rebaked()__
- Вызывается после метода [bake_images](#bake_images_jump).
### Enumerations

enum <a id="ImageCompressMode_jump"></a> __ImageCompressMode__

[ImageCompressMode](#ImageCompressMode_jump) None = 0  
Не использовать сжатие.  

[ImageCompressMode](#ImageCompressMode_jump) S3TC = 1  
Использовать S3TC сжатие.

[ImageCompressMode](#ImageCompressMode_jump) ETC = 2  
Использовать ETC сжатие.

[ImageCompressMode](#ImageCompressMode_jump) ETC2 = 3  
Использовать ETC2 сжатие.

[ImageCompressMode](#ImageCompressMode_jump) BPTC = 4  
Использовать BPTC сжатие.

[ImageCompressMode](#ImageCompressMode_jump) ASTC_4X4 = 5  
Использовать ASTC_4X4 сжатие.

[ImageCompressMode](#ImageCompressMode_jump) ASTC_8X8 = 6  
Использовать ASTC_8X8 сжатие.


enum <a id="Mode_jump"></a> __Mode__

[Mode](#Mode_jump) Source = 0

[Mode](#Mode_jump) Baker = 1

enum <a id="BakeMode_jump"></a> __BakeMode__

[BakeMode](#BakeMode_jump) Save = 0  
[baked_image](#baked_image_jump) сохраняется внутри файла ресурса.  
__ВНИМАНИЕ__: В текущих версиях Godot это может приводить к проблемам с производительностью при работе с большими файлами (90 мб гиф в декодированном виде может весить ~1 гб), данная опция добавлена __на будущее__.  


[BakeMode](#BakeMode_jump) GenerateOnStart = 1  
Уменьшает размер ресурса, не сохраняет запеченные данные.

### Property Descriptions

[PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array) __delta__<a id="delta_jump"></a>

- void set_delta(value: [PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array))
- [PackedInt32Array](https://docs.godotengine.org/en/stable/classes/class_packedint32array.html#packedint32array) get_delta()  

Массив, содержащий время задержки для каждого отдельного кадра.  
Значения хранятся в __единицах задержки GIF__, где __100 единиц = 1 секунда__. 

[Mode](#Mode_jump) __mode__ <a id="mode_jump"></a>
- void set_mode(value: [Mode](#Mode_jump))
- [Mode](#Mode_jump) get_mode()  

Динамически скрывает или отображает свойства,относящиеся к выбранному режиму.

[ImageCompressMode](#ImageCompressMode_jump) __bake_compress__ <a id="bake_compress_jump"></a>

- void set_bake_compress(value: [ImageCompressMode](#ImageCompressMode_jump))
- [ImageCompressMode](#ImageCompressMode_jump) get_bake_compress()  

Определяет алгоритм сжатия, применяемый к сгенерированным изображениям в процессе метода [bake_images()](bake_images_jump).

[BakeMode](#BakeMode_jump) __bake_mode__ <a id="bake_mode_jump"></a>

- void set_bake_mode(value: [BakeMode](#BakeMode_jump))
- [BakeMode](#BakeMode_jump) get_bake_mode()  

Определяет жизненный цикл запеченных текстур.

[Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i) __full_size__ <a id="full_size_jump"></a>
- void set_full_size(value: [Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i))
- [Vector2i](https://docs.godotengine.org/en/stable/classes/class_vector2i.html#class-vector2i) get_full_size()  

Логический размер холста GIF-файла

[PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array) __position__ <a id="position_jump"></a>
- void set_position(value: [PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array))
- [PackedVector2Array](https://docs.godotengine.org/en/stable/classes/class_packedvector2array.html#packedvector2array) get_position()  

Массив, хранящий положение кадра.

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)] __transparent_color_flag__ <a id="transparent_color_flag_jump"></a>
- void set_transparent_color_flag(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)])
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool)] get_transparent_color_flag()  

Есть ли у кадра [transparent_color](#transparent_color_jump).  

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)] __transparent_color__ <a id="transparent_color_jump"></a>
- void set_transparent_color(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)])
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[Color](https://docs.godotengine.org/en/stable/classes/class_color.html)] get_transparent_color()  

Прозрачный цвет кадра.

[Color](https://docs.godotengine.org/en/stable/classes/class_color.html) __background_color__ <a id="background_color_jump"></a>
- void set_background_color(value: [Color](https://docs.godotengine.org/en/stable/classes/class_color.html))
- [Color](https://docs.godotengine.org/en/stable/classes/class_color.html) get_background_color()

Цвет фона GIF-файла.

[PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray) __disposal__ <a id="disposal_jump"></a>
- void set_disposal(value: [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray))
- [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray) get_disposal()

Disposal  метод очистки кадра.  
0 - Disposal не определён.  
1 - Нарисовать следующее изображение поверх текущего..  
2 - Холст следует восстановить до [background_color]().  
3 - Следует восстановить холст до его предыдущего состояния, предшествовавшего созданию текущего изображения. 

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] __baked_image__ <a id="baked_image_jump"></a>
- void set_baked_image(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)])
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] get_baked_image()

Массив текстур, сгенерированный методом [bake_images](#bake_images_jump).

[Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] __source_image__ <a id="source_image_jump"></a>
- void set_source_image(value: [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)])  
if [mode](#mode_jump) is Baker and [bake_mode](#bake_mode_jump) is GenerateOnStart and [baked_image](#baked_image_jump) is empty call [bake_images](#bake_images_jump) method.  
- [Array](https://docs.godotengine.org/en/stable/classes/class_array.html)[[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html)] get_source_image()

Набор исходных кадров, загруженных прямо из GIF файла.

### Описания метода

void __load_gif_from_buffer__(buffer: [PackedByteArray](https://docs.godotengine.org/en/stable/classes/class_packedbytearray.html#packedbytearray), compress_mode: [ImageCompressMode](#ImageCompressMode_jump) = 2)<a id="load_gif_from_buffer_jump"></a>

Декодирует .gif  в текущие поля ресурса [__GifPlayerData__](#GifPlayerData_jump).  
__Оптимизация массивов:__  
Для экономии памяти массивы [disposal](#disposal_jump), [position](#position_jump),[transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump), [delta](#delta_jump) обрезаются. Если конечные элементы идентичны, они удаляются. Если индекс выходит за пределы массива во время воспроизведения, для всех последующих кадров используется последний доступный элемент массива.
Пример: [0, 2, 0, 0, 0, 0] становится [0, 2, 0].

void __load_gif_from_path__(path: [String](https://docs.godotengine.org/en/stable/classes/class_string.html#string), compress_mode: [ImageCompressMode](#ImageCompressMode_jump) = 2)<a id="load_gif_from_path_jump"></a>  

Подготавливает буфер, затем вызывает [load_gif_from_buffer](#load_gif_from_buffer_jump).

void __save_as_gif__(full_path : [String](https://docs.godotengine.org/en/stable/classes/class_string.html#string) = "res://MyGif.gif")<a id="save_as_gif_jump"></a>

Кодирует и сохраняет ресурс [__GifPlayerData__](#GifPlayerData_jump) на диск по указанному пути в виде файла .gif. Уменьшает палитру до 255 цветов на кадр для точной цветопередачи. В процессе используются [source_image](#source_image_jump) или [baked_image](#baked_image_jump),[full_size](#full_size_jump), [position](#position_jump), [disposal](#disposal_jump), [background_color](#background_color_jump), [transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump),[mode](#mode_jump).  

__Примечание:__ Даже если свойство в данный момент не отображается в редакторе, его значения все равно используются в процессе обработки, чтобы гарантировать корректное поведение фрейма в результирующем файле.

__Важное примечание о совместимости__: Поддержка методов очистки кадра [disposal](#disposal_jump) и [delta](#delta_jump) зависит от конкретного просмотрщика.  
В частности, мобильная версия Telegram (в отличие от десктопной) имеет специфические алгоритмы обработки: она может игнорировать динамическую задержку между кадрами и некорректно наслаивать дельта-изменения, что приводит к визуальным багам.  
Общие рекомендации по совместимости: используйте disposal = 0 и delta = 10 при кодировании.

void __bake_images__() <a id="bake_images_jump"></a>  

Generates an [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) array for [baked_image](#baked_image_jump) by processing the raw [source_image](#source_image_jump) frames.During the process using [source_image](#source_image_jump),[full_size](#full_size_jump), [position](#position_jump), [disposal](#disposal_jump), [background_color](#background_color_jump), [transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump).

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __wrapi_valid_frame__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): frame) const  <a id="wrapi_valid_frame_jump"></a>

Оборачивает значение кадра в диапазон от 0 до __размера массива__ (исключительно). __размер массива__ зависит от текущего [mode](#mode_jump).

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __get_frames_count__() const  <a id="get_frames_count_jump"></a>  

Возвращает кол-во кадров из [source_image](#source_image_jump) или [baked_image](#baked_image_jump) в зависимоти от текущего [mode](#mode_jump).

[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) __get_active_image__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): __image_index__) const   <a id="get_active_image_jump"></a>

Возвращает [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) из [source_image](#source_image_jump) если [mode](#mode_jump) Source иначе из [baked_image](#baked_image_jump). __image_index__ зажат размером массива.Возвращает __null__ если __array__ пуст.

[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) __get_frame_source__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): __source_index__) const  <a id="get_frame_source_jump"></a>

Возвращает [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) из [source_image](#source_image_jump) по указанному индексу __source_index__. __source_index__ зажат размером массива.Возвращает __null__ если [source_image](#source_image_jump) пуст.

[ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) __get_frame_baked__([int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int): __baked_index__) const   <a id="get_frame_baked_jump"></a>

Возвращает [ImageTexture](https://docs.godotengine.org/en/stable/classes/class_imagetexture.html) из [baked_image](#baked_image_jump) по указанному индексу __baked_index__. __baked_index__ зажат размером массива.Возвращает __null__ если [baked_image](#baked_image_jump) пуст.

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __get_frame_delta__(__delta_index__ : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const <a id="get_frame_delta_jump"></a>

Возвращает длительность кадра [delta](#delta_jump) по указанному индексу __delta_index__ в __Gifs единицах__ (100 единиц = 1 секунда).Если [delta](#delta_jump) пуст или длительность равна 0 возвращает 10.

[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) __get_frame_delta_float__(__delta_index__ : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const <a id="get_frame_delta_float_jump"></a>

Возвращает __Godot-friendly__ длительность кадра [delta](#delta_jump) по указанному индексу __delta_index__.Оптимизирован для прямого использования в Godot (секунды).Если [delta](#delta_jump) пуст или длительность < 0.01 возвращает 0.01.

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __get_frame_diposal__(__disposal_index__ : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int)) const <a id="get_frame_diposal_jump"></a>

Возвращает метод очистки фрейма [disposal](#disposal_jump).Если [disposal](#disposal_jump) пуст возвращает 0.

[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) __get_frame_position__(__position_index__ : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2)) const <a id="get_frame_position_jump"></a>

Возвращает позицию фрейма их [position](#position_jump).Если [position](#position_jump) пуст возвращает Vector2.ZERO.

[Color](https://docs.godotengine.org/en/stable/classes/class_color.html) __get_frame_transparent_color__(__transparent_color_index__ : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2)) const <a id="get_frame_transparent_color_jump"></a>

Возвращает прозрачный цвет фрейма из [frame_transparent_color](#frame_transparent_color_jump).Если [frame_transparent_color](#frame_transparent_color_jump) пуст возвращает Color(0,0,0,0).

[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) __get_frame_transparent_color_flag__(__transparent_color_flag_index__ : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2)) const <a id="get_frame_transparent_color_flag_jump"></a>

Возвращает флаг прозрачного цвета из [frame_transparent_color_flag](#frame_transparent_color_flag_jump).Если [frame_transparent_color_flag](#frame_transparent_color_flag_jump) пуст возвращает false.

## <a id="GifPlayer2D_jump"></a> GifPlayer2D 
__Наследует__: [Node2D](https://docs.godotengine.org/en/stable/classes/class_node2d.html#class-node2d)__<__[CanvasItem](https://docs.godotengine.org/en/stable/classes/class_canvasitem.html#class-canvasitem)__<__[Node](https://docs.godotengine.org/en/stable/classes/class_node.html#class-node)__<__[Object](https://docs.godotengine.org/en/stable/classes/class_object.html#class-object)  
Специализированный узел для отображения и управления GIF в 2D окружении. [GifPlayer2D](#GifPlayer2D_jump) выступает в качестве визуального компонента для [GifPlayerData](#GifPlayerData_jump).
### Описание
[GifPlayer2D](#GifPlayer2D_jump) визуальный компонент для интеграции GIF. 

### Свойства
| тип  | имя  |
| -----         |:-:   | 
[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) | [play](#play_jump)
[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) | [frame](#frame_jump)
[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) | [speed_scale](#speed_scale_jump)
[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) | [centered](#centered_jump)
[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) | [offset](#offset_jump)
[GifPlayerData](#GifPlayerData_jump) | [gif_player_data](#gif_player_data_jump)

### Сигналы  
__frame_changed()__  
 - Вызывается при изменении [frame](#frame_jump).


### Property Descriptions

[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) __play__ <a id="play_jump"></a>

- void set_play(value : [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool))
- [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) get_play()

Если true, проигрывает анимацию.

[int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) __frame__ <a id="frame_jump"></a>  

- void set_frame(frame : [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int))
- [int](https://docs.godotengine.org/en/stable/classes/class_int.html#class-int) get_frame()

Индекст текущего фрейма анимации.

[float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) __speed_scale__ <a id="speed_scale_jump"></a>  

- void set_speed_scale(speed_scale : [float](https://docs.godotengine.org/en/stable/classes/class_float.html#float))
- [float](https://docs.godotengine.org/en/stable/classes/class_float.html#float) get_speed_scale()

Множитель скорости воспроизведения анимации. Значение 1,0 соответствует нормальной скорости, отрицательные значения приводят к воспроизведению анимации в обратном порядке.

[bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) __centered__ <a id="centered_jump"></a> 

- void set_centered(value : [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool))
- [bool](https://docs.godotengine.org/en/stable/classes/class_bool.html#class-bool) get_centered()

Если true, текстура будет отцентрована.

[Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) __offset__ <a id="offset_jump"></a> 

- void set_offset(new_offset : [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2))
- [Vector2](https://docs.godotengine.org/en/stable/classes/class_vector2.html#class-vector2) get_offset()

Смещение текстуры.

[GifPlayerData](#GifPlayerData_jump) __gif_player_data__ <a id="gif_player_data_jump"></a> 

- void set_gif_player_data(new_gif_player_data : [GifPlayerData](#GifPlayerData_jump))
- [GifPlayerData](#GifPlayerData_jump) get_gif_player_data()

[GifPlayerData](#GifPlayerData_jump).

### Плохо & хорошо
очень плохо:
```gdscript
var my_var : Vector2 = position[my_index]
```
плохо:
```gdscript
var my_var : Vector2 = position[ clamp(my_index, 0, position.size() - 1) ]
```
ок но плохо:
```gdscript
var my_var : Vector2 = Vector2.ZERO
if position.size() > 0:
  my_var = position[ clamp(my_index, 0, position.size() - 1) ]
```
хорошо:
```gdscript
var my_var : Vector2 = get_frame_position(my_index)
```
то же относится и к массивам [delta](#delta_jump), [position](#position_jump), [disposal](#disposal_jump), [transparent_color](#transparent_color_jump), [transparent_color_flag](#transparent_color_flag_jump).