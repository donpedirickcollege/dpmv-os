#ifndef SOUND_SYSTEM_H
#define SOUND_SYSTEM_H

#include <stdint.h>
#include <stdbool.h>
#include "applications.h"

#define MAX_AUDIO_CHANNELS 32
#define MAX_SOUND_EFFECTS 100
#define AUDIO_BUFFER_SIZE 4096

typedef enum {
    SOUND_TYPE_SYSTEM = 0,
    SOUND_TYPE_UI = 1,
    SOUND_TYPE_NOTIFICATION = 2,
    SOUND_TYPE_WINDOW = 3,
    SOUND_TYPE_MENU = 4,
    SOUND_TYPE_SECURITY = 5,
    SOUND_TYPE_MEDIA = 6,
    SOUND_TYPE_COMMUNICATION = 7
} sound_type_t;

typedef enum {
    SOUND_STARTUP = 0,
    SOUND_SHUTDOWN = 1,
    SOUND_LOGIN = 2,
    SOUND_LOGOUT = 3,
    SOUND_CLICK = 4,
    SOUND_HOVER = 5,
    SOUND_FOCUS = 6,
    SOUND_ERROR = 7,
    SOUND_SUCCESS = 8,
    SOUND_WINDOW_OPEN = 9,
    SOUND_WINDOW_CLOSE = 10,
    SOUND_WINDOW_MINIMIZE = 11,
    SOUND_WINDOW_MAXIMIZE = 12,
    SOUND_WINDOW_SNAP = 13,
    SOUND_MENU_OPEN = 14,
    SOUND_MENU_CLOSE = 15,
    SOUND_MENU_SELECT = 16,
    SOUND_NOTIFICATION = 17,
    SOUND_TASK_COMPLETE = 18,
    SOUND_DEVICE_CONNECT = 19,
    SOUND_DEVICE_DISCONNECT = 20,
    SOUND_SECURITY_ALERT = 21,
    SOUND_SCAN_COMPLETE = 22,
    SOUND_THREAT_DETECTED = 23
} system_sound_id_t;

typedef struct {
    char riff_header[4];
    uint32_t wav_size;
    char wave_header[4];
    char fmt_header[4];
    uint32_t fmt_chunk_size;
    uint16_t audio_format;
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t sample_alignment;
    uint16_t bit_depth;
    char data_header[4];
    uint32_t data_bytes;
} wav_header_t;

typedef struct {
    char file_path[256];
    sound_type_t type;
    bool loaded;
    uint32_t duration;
    uint32_t sample_rate;
    uint16_t channels;
    void* data;
    uint32_t data_size;
} sound_effect_t;

typedef struct {
    bool active;
    sound_effect_t* effect;
    uint32_t position;
    float volume;
    float pan;
    bool loop;
    bool finished;
    float position_x;
    float position_y;
    float position_z;
} audio_channel_t;

typedef struct {
    uint32_t sample_rate;
    uint16_t bit_depth;
    uint16_t channels;
    uint32_t buffer_size;
    uint32_t active_sounds;
    uint32_t master_volume;
    bool muted;
    bool spatial_audio_enabled;
    audio_channel_t audio_channels[MAX_AUDIO_CHANNELS];
    bool channels_active[MAX_AUDIO_CHANNELS];
    uint32_t channel_volumes[MAX_AUDIO_CHANNELS];
} sound_engine_t;

typedef struct {
    uint32_t system_volume;
    uint32_t media_volume;
    uint32_t notification_volume;
    uint32_t microphone_volume;
    uint32_t communication_volume;
    bool system_muted;
    bool media_muted;
    bool notification_muted;
    bool microphone_muted;
    bool communication_muted;
} audio_mixer_t;

typedef struct {
    sound_effect_t startup;
    sound_effect_t shutdown;
    sound_effect_t login;
    sound_effect_t logout;
    sound_effect_t click;
    sound_effect_t hover;
    sound_effect_t focus;
    sound_effect_t error;
    sound_effect_t success;
    sound_effect_t notification_default;
    sound_effect_t notification_info;
    sound_effect_t notification_warning;
    sound_effect_t notification_error;
    sound_effect_t notification_success;
    sound_effect_t window_open;
    sound_effect_t window_close;
    sound_effect_t window_minimize;
    sound_effect_t window_maximize;
    sound_effect_t window_snap;
    sound_effect_t menu_open;
    sound_effect_t menu_close;
    sound_effect_t menu_select;
    sound_effect_t task_complete;
    sound_effect_t device_connect;
    sound_effect_t device_disconnect;
    sound_effect_t security_alert;
    sound_effect_t scan_complete;
    sound_effect_t threat_detected;
} system_sounds_t;

extern sound_engine_t sound_engine;
extern audio_mixer_t audio_mixer;
extern system_sounds_t system_sounds;

void init_sound_system(void);
void shutdown_sound_system(void);

void init_sound_engine(void);
void init_audio_mixer(void);
void load_system_sounds(void);
void setup_audio_routing(void);
void init_spatial_audio(void);

void load_sound_effect(sound_effect_t* effect, const char* file_path, sound_type_t type);
void unload_sound_effect(sound_effect_t* effect);
void unload_all_sound_effects(void);
bool load_audio_file(sound_effect_t* effect);

void play_sound_effect(sound_effect_t* effect, float volume, float pan, bool loop);
void play_system_sound(system_sound_id_t sound_id);
void play_notification_sound(notification_type_t type);
void play_click_sound(void);
void play_window_snap_sound(void);
void play_desktop_switch_sound(void);

int find_free_audio_channel(void);
void start_audio_playback(int channel);
void stop_audio_playback(int channel);
void update_audio_channel(int channel);

void set_master_volume(uint32_t volume);
uint32_t get_master_volume(void);
void mute_master_volume(bool mute);
bool is_master_muted(void);

void set_volume_for_type(sound_type_t type, uint32_t volume);
float get_volume_for_sound_type(sound_type_t type);
void mute_sound_type(sound_type_t type, bool mute);

void apply_spatial_effects(int channel, float x, float y, float z);
void setup_hrtf_processing(void);
void init_room_simulation(void);
void configure_speaker_positions(void);
void calculate_hrtf_coefficients(int channel);
void update_channel_processing(int channel);

void update_audio_system(void);
void process_audio_effects(void);
void update_spatial_audio(void);
void mix_audio_channels(void);

void init_audio_hardware(void);
bool init_audio_device(void);
device_t* get_audio_device(void);
void configure_audio_buffers(void);
void setup_audio_interrupts(void);
void enable_audio_output(void);
void disable_audio_output(void);
void cleanup_audio_buffers(void);
void update_hardware_volume(void);

void setup_audio_processing(void);
void init_reverb_engine(void);
void init_equalizer(void);
void setup_mixer_channels(void);
void init_audio_effects(void);
void update_mixer_settings(void);
void setup_audio_stream(int channel);
void enable_audio_channel(int channel);
void disable_audio_channel(int channel);

#endif