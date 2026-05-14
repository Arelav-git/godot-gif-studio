#include "gif_player_data.h"
#include "gif_thread_pool.h"
#include "godot_cpp/classes/time.hpp"
#include "godot_cpp/classes/file_access.hpp"
#include "godot_cpp/classes/os.hpp"
#include "global"

#include <thread>
#include <iostream>

using namespace godot;

constexpr int MAX_TABLE_SIZE = 4096;

struct LZWConfig {
    const bool has_alpha;
    const uint8_t alpha_index;
    const uint8_t lzw_minimum_code_size;
    const uint8_t* buffer;
    const std::size_t local_flag_byte;
    std::mutex& mutex;
    const std::size_t buffer_size;
    uint8_t* img_ptrw;
    uint8_t* img_end_ptr;
};

struct LZWEntry {
private:
    bool need_continue = true;
    const uint8_t base_code_size;
    uint8_t sub_block_data = 0;
    int8_t code_size;
    int8_t bit_in_buffer = 0;
    uint16_t prevcode = 0;
    const uint16_t code_clear;
    const uint16_t code_eoi;
    uint16_t iteration;
    uint16_t mask;
    uint16_t code_holder_size = 0;
    uint64_t bitBuffer = 0;
    const uint8_t* buffer;
    uint8_t* img_ptrw;
    uint8_t* img_end_ptr;
    uint8_t color_table[1024];
    uint8_t table_value[MAX_TABLE_SIZE];
    uint16_t table_extends[MAX_TABLE_SIZE];
    

public:
    explicit LZWEntry(const LZWConfig& config) noexcept: 
    base_code_size(config.lzw_minimum_code_size + 1), 
    code_clear(1 << config.lzw_minimum_code_size),
    code_eoi(code_clear + 1),
    buffer(config.buffer),
    img_ptrw(config.img_ptrw),
    img_end_ptr(config.img_end_ptr)
    {
        const bool is_local = buffer[config.local_flag_byte] >> 7 != 0;
        const std::size_t start_table = is_local ? config.local_flag_byte + 1 : 13;
        
        std::size_t entry_offset = 0;
        {        
            if (!is_local) {std::lock_guard<std::mutex> lock(config.mutex);}
            const size_t table_size = 3 * ( 1 << ((((is_local) ? buffer[config.local_flag_byte] : buffer[10]) & 0b111) + 1));
            const size_t end_table = start_table + table_size;
            for (size_t i = start_table; i < end_table; i += 3) {
                color_table[entry_offset + 0] = buffer[i + 0];
                color_table[entry_offset + 1] = buffer[i + 1];
                color_table[entry_offset + 2] = buffer[i + 2];
                color_table[entry_offset + 3] = 255;
                entry_offset += 4;
            }
            if (is_local) {buffer += table_size;}
        }
        if (config.has_alpha) { color_table[config.alpha_index * 4 + 3] = 0; }
        buffer += config.local_flag_byte + 2;
        for (uint_fast16_t i = 0 ; i < code_clear;i++){
            table_value[i] = i;
        }
        clear_call();
    }

private:

    inline void clear_call() noexcept {
        code_size = static_cast<int8_t>(base_code_size);
        mask = static_cast<uint16_t>(1 << code_size) - 1;
        iteration = static_cast<uint16_t>(code_clear) + 1;
    }

    inline void fill_bitbuffer() noexcept {
        if (sub_block_data > 4) [[likely]] {
            uint32_t tmp = 0;
            std::memcpy(&tmp, buffer, 4);
            bitBuffer |= static_cast<uint64_t>(tmp) << bit_in_buffer;
            buffer += 4;
            bit_in_buffer += 32;
            sub_block_data -= 4;
        }
        else {
            while (bit_in_buffer < code_size && need_continue) {
                bitBuffer |= static_cast<uint64_t>(*buffer++) << bit_in_buffer;
                bit_in_buffer += 8;
                sub_block_data--;
                if (sub_block_data == 0) {
                    sub_block_data = *buffer++;
                    if (sub_block_data == 0) { need_continue = false; }
                }
            }
        }
    }

    [[nodiscard]] inline uint_fast16_t get_code() noexcept {
        if (bit_in_buffer < code_size && need_continue) { fill_bitbuffer(); }
        const uint16_t code = bitBuffer & mask;
        bitBuffer >>= code_size;
        bit_in_buffer -= code_size;
        return code;
    }

    #define code_init(action) \
    while (code == code_clear) { code = get_code(); }\
    if (code == code_clear + 1) { action; }\
    prevcode = code;\
    untie_chain(code);

    #define set_pixel(action) \
    if (img_ptrw >= img_end_ptr) [[unlikely]] {\
        print_error("out of pixel buffer,gif corrupted");\
        need_continue = false;\
        action;\
    }\
    std::memcpy(img_ptrw, &color_table[k * 4], 4);\
    img_ptrw += 4;
    
    inline uint16_t untie_chain(uint16_t code) noexcept {
        uint8_t buff[MAX_TABLE_SIZE];
        uint16_t top = 0;
        while (code >= code_clear) {
            buff[top++] = table_value[code];
            code = table_extends[code];
            if (top > 4095) [[unlikely]] {
                print_error("untie_chain too long chain,gif corrupted");
                need_continue = false;
                return 0;
            }
        }
        buff[top++] = table_value[code];
        while (top > 0) {
            const int k = buff[--top];
            set_pixel(return 0);
        }
        return code;
    }

public:
    void decode() noexcept {
        sub_block_data = *buffer++;
        uint16_t code = get_code();
        code_init(need_continue = false);
        while (need_continue) [[likely]] {
            code = get_code();
            if (code == code_clear) [[unlikely]] {
                clear_call();
                code = get_code();
                code_init(break);
                continue;
            }
            if (code == code_eoi) [[unlikely]] { break; }
            uint16_t k = 0;
            if (code <= iteration) { 
                k = untie_chain(code);
            }
            else {
                k = untie_chain(prevcode);
                set_pixel(return);
            }
            if (iteration > 4093) { continue; }
            iteration++;
            table_value[iteration] = k;
            table_extends[iteration] = prevcode;
            if (iteration == mask){
                code_size++;
                mask = (1 << code_size) - 1;
            }
            prevcode = code;
        }
    }

    #undef set_pixel
    #undef code_init

};

static void decode_lzw(
    const uint8_t* buffer,
    std::size_t byte_offset,
    std::mutex& mutex,
    Image& img,
    const std::size_t local_flag_byte,
    const std::size_t buffer_size,
    const Vector2i _size,
    const bool has_alpha,
    const uint_fast8_t alpha_index
){
    const uint_fast8_t lzw_minimum_code_size = buffer[byte_offset];
    ERR_FAIL_COND_MSG(lzw_minimum_code_size < 2 || lzw_minimum_code_size > 12,"lzw_minimum_code_size is out of hint: "+ UtilityFunctions::str(lzw_minimum_code_size));
    const std::size_t img_data_size =_size.x  * _size.y * 4;
    PackedByteArray img_data = PackedByteArray();
    img_data.resize(img_data_size);
    uint8_t* img_ptrw = img_data.ptrw();
    LZWEntry lzw_entry({
        .has_alpha = has_alpha,
        .alpha_index = alpha_index,
        .lzw_minimum_code_size = lzw_minimum_code_size,
        .buffer = buffer,
        .local_flag_byte = local_flag_byte,
        .mutex = mutex,
        .buffer_size = buffer_size,
        .img_ptrw = img_ptrw,
        .img_end_ptr = img_ptrw + img_data_size
    });
    lzw_entry.decode();

    img.set_data(_size.x, _size.y, false, Image::FORMAT_RGBA8, img_data);
}

void GifPlayerData::load_gif_from_path(const String &path,ImageCompressMode compress_mode) {
    Ref<FileAccess> f = FileAccess::open(path,FileAccess::ModeFlags::READ);
    ERR_FAIL_COND_MSG(f.is_null(),"FileAccess::get_open_error: " + UtilityFunctions::str(FileAccess::get_open_error()));
    load_gif_from_buffer(f->get_buffer(f->get_length()),compress_mode);
}

#pragma region support_stuff
    
void GifPlayerData::clear() noexcept {
    full_size = Vector2(0,0);
    background_color = Color(1,1,1,0);
    delta.clear();
    source_image.clear();
    position.clear();
    disposal.clear();
    image.clear();
    transparent_color_flag.clear();
    transparent_color.clear();
    
}

void GifPlayerData::read_end(const TypedArray<Image>& image_array) {
    const uint_fast32_t img_size = image_array.size();
    source_image.resize(img_size);
    for (uint_fast32_t i = 0; i < img_size;i++) {
        source_image[i] = ImageTexture::create_from_image(image_array[i]);
    }
    remove_duplicates_from_end<PackedInt32Array>(delta);
    remove_duplicates_from_end<PackedByteArray>(disposal);
    remove_duplicates_from_end<std::vector<bool>>(transparent_color_flag);
    remove_duplicates_from_end<TypedArray<Color>>(transparent_color);
    remove_duplicates_from_end<PackedVector2Array>(position);
    emit_changed();
    notify_property_list_changed();
}

bool skip_sub_blocks(const uint8_t* buffer, std::size_t& byte_offset,const std::size_t& buffer_size) {
    while (buffer[byte_offset] != 0) {
        if (byte_offset + buffer[byte_offset] > buffer_size) {
            _err_print_error(FUNCTION_STR, __FILE__, __LINE__, "","out of buffer,byte offset: " + UtilityFunctions::str(byte_offset + buffer[byte_offset]) + " buffer size: " + UtilityFunctions::str(buffer_size));
            return true;
        }
        byte_offset += buffer[byte_offset] + 1;
    }
    return false;
}

#pragma endregion support_stuff

static bool hint_check(const std::size_t byte_offset,const std::size_t buffer_size,const String& message) {
    if (byte_offset > buffer_size) {
        ERR_PRINT(UtilityFunctions::str(message) + " out of buffer,byte offset: " + UtilityFunctions::str(byte_offset) + " buffer size: " + UtilityFunctions::str(buffer_size));
        return true;
    }
    return false;
}

struct Reader {
    std::mutex mutex;
    GifThreadPool* thread_pool = GifThreadPool::get_singleton();
    const uint8_t* buffer;
    const uint8_t* const end_buffer;
    TypedArray<Image> image_array = {};
};

void GifPlayerData::load_gif_from_buffer(PackedByteArray const _buffer,ImageCompressMode compress_mode) {
    uint64_t time1 = Time::get_singleton()->get_ticks_msec(); //time
    GifThreadPool* thread_pool = GifThreadPool::get_singleton();
    TypedArray<Image> image_array = {};
    std::mutex mutex;
    const uint8_t* buffer = _buffer.ptr();
    clear();
    const std::size_t buffer_size = _buffer.size() - 1;
    std::size_t byte_offset = 13;// 13 - global color table start
    if (hint_check(byte_offset,buffer_size,"")) { return; }
    {
        String header;
        header.parse_utf8((const char*)buffer, 6);
        ERR_FAIL_COND_MSG(header != "GIF89a","gif header must be GIF89a,current header: " + header);
    }
    full_size = Vector2(buffer[6] | (buffer[7] << 8),buffer[8] | (buffer[9] << 8));
    const bool global_color_table_flag = buffer[10] >> 7 != 0;
    const uint_fast8_t background_color_index = buffer[11];
    std::vector<uint_fast16_t> transparent_color_index = {};
    transparent_color_index.reserve(100);
    transparent_color_flag.reserve(100);
    if (global_color_table_flag == true) {
        const uint_fast16_t pow_table =3 * (1 << ((buffer[10] & 0b111) + 1));
        if (hint_check(13 + pow_table,buffer_size,"global_color_table")) { return; }
        const uint_fast16_t bg_index = byte_offset + 3 * background_color_index;
        background_color.r = buffer[bg_index] / 255.f;
        background_color.g = buffer[bg_index + 1] / 255.f;
        background_color.b = buffer[bg_index + 2] / 255.f;
        background_color.a = 1.0f;
        byte_offset += pow_table;
    }
    byte_offset -= 1;
    
    bool last_alpha_flag = false;
    uint8_t last_alpha_color_index = 0;
    while (byte_offset < buffer_size) {
        byte_offset += 1;
        const uint_fast8_t value = buffer[byte_offset];
        if (value == Extension_Introducer) {
            byte_offset += 1;
            if (hint_check(byte_offset + 1,buffer_size,"Extension_Introducer")) [[unlikely]] { break; }
            const uint_fast8_t label = buffer[byte_offset];
            if (label == Graphic_Control_Label) {
                if (hint_check(byte_offset + 6,buffer_size,"Graphic_Control_Label")) [[unlikely]] { break; }
                const uint_fast32_t _delta = buffer[byte_offset + 3]  | (buffer[byte_offset + 4] << 8);
                _delta == 0 ? delta.push_back(10) : delta.push_back(_delta);
                disposal.push_back((buffer[byte_offset + 2] >> 2) & 0b111 );
                last_alpha_flag = (buffer[byte_offset + 2]) & 1;
                transparent_color_flag.push_back(last_alpha_flag);
                last_alpha_color_index = buffer[byte_offset + 5];
                transparent_color_index.push_back(last_alpha_color_index);
                byte_offset += 6;
            }
            else if (label == Comment_Extension_Label) {
                if (hint_check(byte_offset + 2,buffer_size,"Comment_Extension_Label")) [[unlikely]] { break; }
                byte_offset += 1;
                std::string comment = ""; //add to GifPlayerData and export it
                bool need_break = false;
                uint_fast8_t block_size = buffer[byte_offset];
                while (block_size != 0) {
                    need_break = hint_check(byte_offset + buffer[byte_offset] + 1,buffer_size,"Comment_Extension_Label");
                    if (need_break) [[unlikely]] { break; }
                    byte_offset++;
                    comment.append(static_cast<const char*>(static_cast<const void*>(&buffer[byte_offset])), block_size);
                    byte_offset += block_size;
                    block_size = buffer[byte_offset];
                }
                std::cout << "found comment: " << comment << std::endl;
                if (need_break) [[unlikely]] { break; }
            }
            else if (label == Plain_Text_Extension) {
                if (hint_check(byte_offset + 1,buffer_size,"Plain_Text_Extension")) [[unlikely]] { break; }
                byte_offset += 1;
                if (skip_sub_blocks(buffer,byte_offset,buffer_size)) [[unlikely]] { break; }
            }
            else if (label == Application_Extension) {
                if (hint_check(byte_offset + 13,buffer_size,"Image_Separator")) [[unlikely]] { break; }
                byte_offset += 13;
                if (skip_sub_blocks(buffer,byte_offset,buffer_size)) [[unlikely]] { break; }
            }
            else {
                //unknown marker debug track
            }
        }
        else if (value == Image_Separator) {
            if (hint_check(byte_offset + 11,buffer_size,"Image_Separator")) [[unlikely]] { break; }
            byte_offset += 1;
            const uint_fast32_t index = image_array.size();
            if (transparent_color_flag.size() < index + 1) [[unlikely]] {
                //print_error("gif is corrupted transparent_color_flag.size() < index");
                break;
            }
            position.push_back(Vector2(
                buffer[byte_offset] | (buffer[byte_offset + 1] << 8),
                buffer[byte_offset + 2] | (buffer[byte_offset + 3] << 8))
            );
            const uint16_t size_x = buffer[byte_offset + 4] | (buffer[byte_offset + 5] << 8);
            const uint16_t size_y = buffer[byte_offset + 6] | (buffer[byte_offset + 7] << 8);
            Ref<Image> img = Image::create_empty(
                2,
                2,
                false,
                Image::Format::FORMAT_RGBA8
            );
            image_array.push_back(img);
            const std::size_t flag_byte = byte_offset + 8;
            const bool local_color_table_flag = buffer[flag_byte] >> 7 != 0;
            if (local_color_table_flag == true) {
                const uint_fast16_t size_of_local_color_table = 3 *  (1 << ((buffer[byte_offset + 8] & 0b111) + 1)); 
                if (hint_check(byte_offset + size_of_local_color_table + 10,buffer_size,"Image_Separator")) { break; }
                const uint_fast16_t target_index = byte_offset + 9 + transparent_color_index[index] * 3;
                const Color color = Color(
                    buffer[target_index] / 255.0f,
                    buffer[target_index + 1]/ 255.0f,
                    buffer[target_index + 2] / 255.0f,
                    1.0f);
                transparent_color.push_back(color);
                byte_offset += size_of_local_color_table;
            }
            else if (global_color_table_flag == false) {
                print_error("gif corrupted,local and global color table flag = false,byte offset: ",byte_offset + 8);
                break;
            }
            else {
                const uint_fast16_t target_index = 13 + transparent_color_index[index] * 3;
                const Color color = Color(
                    buffer[target_index] / 255.0f,
                    buffer[target_index + 1]/ 255.0f,
                    buffer[target_index + 2] / 255.0f,
                    1.0f);
                transparent_color.push_back(color);
            }
            byte_offset += 10;
            const std::size_t lzw_start_byte = byte_offset - 1;
            if (skip_sub_blocks(buffer,byte_offset,buffer_size)) [[unlikely]] { break; }

            thread_pool->add_task(std::bind(&decode_lzw,buffer,lzw_start_byte,std::ref(mutex),std::ref(*img.ptr()),flag_byte,buffer_size,Vector2i(size_x,size_y),last_alpha_flag,last_alpha_color_index));
        }
        else if (value == Trailer) [[unlikely]] {break;}
    }
    thread_pool->wait_all_tasks();
    uint64_t time2 = Time::get_singleton()->get_ticks_msec(); //time
    std::cout << "gif loaded in: " << time2 - time1 << " ms" << std::endl;
    set_mode(get_bake_mode(image_array,transparent_color_flag));
    if (mode == Mode::Baker && compress_mode != ImageCompressMode::None) { WARN_PRINT("you select compression but mode == Baker,hope you know what you are doing"); }
    apply_compression(image_array,compress_mode);
    read_end(image_array);
    if (mode == Mode::Baker) {
        bake_images();
    }
}
