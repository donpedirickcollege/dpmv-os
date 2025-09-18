#include "sound_system.h"
#include "kernel.h"
#include "memory.h"
#include "drivers.h"

static sound_engine_t sound_engine;
static audio_mixer_t audio_mixer;
static system_sounds_t system_sounds;

void init_sound_system(void) {
    init_audio_hardware();
    init_sound_engine();
    init_audio_mixer();
    load_system_sounds();
    setup_audio_routing();
    init_spatial_audio();
}

void init_sound_engine(void) {
    sound_engine.sample_rate = 48000;
    sound_engine.bit_depth = 24;
    sound_engine.channels = 2;
    sound_engine.buffer_size = 1024;
    sound_engine.active_sounds = 0;
    sound_engine.master_volume = 80;
    sound_engine.muted = false;
    sound_engine.spatial_audio_enabled = true;
    
    for (int i = 0; i < MAX_AUDIO_CHANNELS; i++) {
        sound_engine.channels_active[i] = false;
        sound_engine.channel_volumes[i] = 100;
    }
    
    setup_audio_processing();
    init_reverb_engine();
    init_equalizer();
}

void init_audio_mixer(void) {
    audio_mixer.system_volume = 80;
    audio_mixer.media_volume = 70;
    audio_mixer.notification_volume = 60;
    audio_mixer.microphone_volume = 75;
    audio_mixer.communication_volume = 85;
    
    audio_mixer.system_muted = false;
    audio_mixer.media_muted = false;
    audio_mixer.notification_muted = false;
    audio_mixer.microphone_muted = false;
    audio_mixer.communication_muted = false;
    
    setup_mixer_channels();
    init_audio_effects();
}

void load_system_sounds(void) {
    load_sound_effect(&system_sounds.startup, "/sounds/startup.wav", SOUND_TYPE_SYSTEM);
    load_sound_effect(&system_sounds.shutdown, "/sounds/shutdown.wav", SOUND_TYPE_SYSTEM);
    load_sound_effect(&system_sounds.login, "/sounds/login.wav", SOUND_TYPE_SYSTEM);
    load_sound_effect(&system_sounds.logout, "/sounds/logout.wav", SOUND_TYPE_SYSTEM);
    
    load_sound_effect(&system_sounds.click, "/sounds/click.wav", SOUND_TYPE_UI);
    load_sound_effect(&system_sounds.hover, "/sounds/hover.wav", SOUND_TYPE_UI);
    load_sound_effect(&system_sounds.focus, "/sounds/focus.wav", SOUND_TYPE_UI);
    load_sound_effect(&system_sounds.error, "/sounds/error.wav", SOUND_TYPE_UI);
    load_sound_effect(&system_sounds.success, "/sounds/success.wav", SOUND_TYPE_UI);
    
    load_sound_effect(&system_sounds.notification_default, "/sounds/notification.wav", SOUND_TYPE_NOTIFICATION);
    load_sound_effect(&system_sounds.notification_info, "/sounds/notification-info.wav", SOUND_TYPE_NOTIFICATION);
    load_sound_effect(&system_sounds.notification_warning, "/sounds/notification-warning.wav", SOUND_TYPE_NOTIFICATION);
    load_sound_effect(&system_sounds.notification_error, "/sounds/notification-error.wav", SOUND_TYPE_NOTIFICATION);
    load_sound_effect(&system_sounds.notification_success, "/sounds/notification-success.wav", SOUND_TYPE_NOTIFICATION);
    
    load_sound_effect(&system_sounds.window_open, "/sounds/window-open.wav", SOUND_TYPE_WINDOW);
    load_sound_effect(&system_sounds.window_close, "/sounds/window-close.wav", SOUND_TYPE_WINDOW);
    load_sound_effect(&system_sounds.window_minimize, "/sounds/window-minimize.wav", SOUND_TYPE_WINDOW);
    load_sound_effect(&system_sounds.window_maximize, "/sounds/window-maximize.wav", SOUND_TYPE_WINDOW);
    load_sound_effect(&system_sounds.window_snap, "/sounds/window-snap.wav", SOUND_TYPE_WINDOW);
    
    load_sound_effect(&system_sounds.menu_open, "/sounds/menu-open.wav", SOUND_TYPE_MENU);
    load_sound_effect(&system_sounds.menu_close, "/sounds/menu-close.wav", SOUND_TYPE_MENU);
    load_sound_effect(&system_sounds.menu_select, "/sounds/menu-select.wav", SOUND_TYPE_MENU);
    
    load_sound_effect(&system_sounds.task_complete, "/sounds/task-complete.wav", SOUND_TYPE_SYSTEM);
    load_sound_effect(&system_sounds.device_connect, "/sounds/device-connect.wav", SOUND_TYPE_SYSTEM);
    load_sound_effect(&system_sounds.device_disconnect, "/sounds/device-disconnect.wav", SOUND_TYPE_SYSTEM);
    
    load_sound_effect(&system_sounds.security_alert, "/sounds/security-alert.wav", SOUND_TYPE_SECURITY);
    load_sound_effect(&system_sounds.scan_complete, "/sounds/scan-complete.wav", SOUND_TYPE_SECURITY);
    load_sound_effect(&system_sounds.threat_detected, "/sounds/threat-detected.wav", SOUND_TYPE_SECURITY);
}

void load_sound_effect(sound_effect_t* effect, const char* file_path, sound_type_t type) {
    strcpy(effect->file_path, file_path);
    effect->type = type;
    effect->loaded = false;
    effect->duration = 0;
    effect->sample_rate = 0;
    effect->channels = 0;
    effect->data = NULL;
    effect->data_size = 0;
    
    if (load_audio_file(effect)) {
        effect->loaded = true;
        printf("Loaded sound effect: %s\n", file_path);
    } else {
        printf("Failed to load sound effect: %s\n", file_path);
    }
}

bool load_audio_file(sound_effect_t* effect) {
    int fd = dpmvfs_open(effect->file_path, O_READ, 0);
    if (fd < 0) return false;
    
    wav_header_t wav_header;
    int bytes_read = dpmvfs_read(fd, &wav_header, sizeof(wav_header));
    if (bytes_read != sizeof(wav_header)) {
        dpmvfs_close(fd);
        return false;
    }
    
    if (strncmp(wav_header.riff_header, "RIFF", 4) != 0 ||
        strncmp(wav_header.wave_header, "WAVE", 4) != 0) {
        dpmvfs_close(fd);
        return false;
    }
    
    effect->sample_rate = wav_header.sample_rate;
    effect->channels = wav_header.num_channels;
    effect->duration = (wav_header.data_bytes / wav_header.byte_rate) * 1000;
    effect->data_size = wav_header.data_bytes;
    
    effect->data = kmalloc(effect->data_size);
    if (!effect->data) {
        dpmvfs_close(fd);
        return false;
    }
    
    bytes_read = dpmvfs_read(fd, effect->data, effect->data_size);
    dpmvfs_close(fd);
    
    return bytes_read == effect->data_size;
}

void play_sound_effect(sound_effect_t* effect, float volume, float pan, bool loop) {
    if (!effect || !effect->loaded || !effect->data) return;
    
    int channel = find_free_audio_channel();
    if (channel == -1) return;
    
    audio_channel_t* audio_channel = &sound_engine.audio_channels[channel];
    audio_channel->active = true;
    audio_channel->effect = effect;
    audio_channel->position = 0;
    audio_channel->volume = volume;
    audio_channel->pan = pan;
    audio_channel->loop = loop;
    audio_channel->finished = false;
    
    sound_engine.channels_active[channel] = true;
    sound_engine.active_sounds++;
    
    start_audio_playback(channel);
}

void play_system_sound(system_sound_id_t sound_id) {
    sound_effect_t* effect = NULL;
    float volume = get_volume_for_sound_type(SOUND_TYPE_SYSTEM);
    
    switch (sound_id) {
        case SOUND_STARTUP:
            effect = &system_sounds.startup;
            break;
        case SOUND_SHUTDOWN:
            effect = &system_sounds.shutdown;
            break;
        case SOUND_LOGIN:
            effect = &system_sounds.login;
            break;
        case SOUND_LOGOUT:
            effect = &system_sounds.logout;
            break;
        case SOUND_CLICK:
            effect = &system_sounds.click;
            volume = get_volume_for_sound_type(SOUND_TYPE_UI);
            break;
        case SOUND_HOVER:
            effect = &system_sounds.hover;
            volume = get_volume_for_sound_type(SOUND_TYPE_UI);
            break;
        case SOUND_ERROR:
            effect = &system_sounds.error;
            volume = get_volume_for_sound_type(SOUND_TYPE_UI);
            break;
        case SOUND_SUCCESS:
            effect = &system_sounds.success;
            volume = get_volume_for_sound_type(SOUND_TYPE_UI);
            break;
        case SOUND_WINDOW_OPEN:
            effect = &system_sounds.window_open;
            volume = get_volume_for_sound_type(SOUND_TYPE_WINDOW);
            break;
        case SOUND_WINDOW_CLOSE:
            effect = &system_sounds.window_close;
            volume = get_volume_for_sound_type(SOUND_TYPE_WINDOW);
            break;
        case SOUND_WINDOW_SNAP:
            effect = &system_sounds.window_snap;
            volume = get_volume_for_sound_type(SOUND_TYPE_WINDOW);
            break;
        case SOUND_NOTIFICATION:
            effect = &system_sounds.notification_default;
            volume = get_volume_for_sound_type(SOUND_TYPE_NOTIFICATION);
            break;
        case SOUND_SECURITY_ALERT:
            effect = &system_sounds.security_alert;
            volume = get_volume_for_sound_type(SOUND_TYPE_SECURITY);
            break;
        default:
            return;
    }
    
    if (effect) {
        play_sound_effect(effect, volume, 0.0f, false);
    }
}

void play_notification_sound(notification_type_t type) {
    sound_effect_t* effect = NULL;
    float volume = get_volume_for_sound_type(SOUND_TYPE_NOTIFICATION);
    
    switch (type) {
        case NOTIFICATION_INFO:
            effect = &system_sounds.notification_info;
            break;
        case NOTIFICATION_WARNING:
            effect = &system_sounds.notification_warning;
            break;
        case NOTIFICATION_ERROR:
            effect = &system_sounds.notification_error;
            break;
        case NOTIFICATION_SUCCESS:
            effect = &system_sounds.notification_success;
            break;
        default:
            effect = &system_sounds.notification_default;
            break;
    }
    
    if (effect) {
        play_sound_effect(effect, volume, 0.0f, false);
    }
}

void play_click_sound(void) {
    float volume = get_volume_for_sound_type(SOUND_TYPE_UI) * 0.7f;
    play_sound_effect(&system_sounds.click, volume, 0.0f, false);
}

void play_window_snap_sound(void) {
    float volume = get_volume_for_sound_type(SOUND_TYPE_WINDOW);
    play_sound_effect(&system_sounds.window_snap, volume, 0.0f, false);
}

void play_desktop_switch_sound(void) {
    float volume = get_volume_for_sound_type(SOUND_TYPE_SYSTEM) * 0.8f;
    play_sound_effect(&system_sounds.menu_select, volume, 0.0f, false);
}

int find_free_audio_channel(void) {
    for (int i = 0; i < MAX_AUDIO_CHANNELS; i++) {
        if (!sound_engine.channels_active[i]) {
            return i;
        }
    }
    return -1;
}

void start_audio_playback(int channel) {
    if (channel < 0 || channel >= MAX_AUDIO_CHANNELS) return;
    
    audio_channel_t* audio_channel = &sound_engine.audio_channels[channel];
    if (!audio_channel->active || !audio_channel->effect) return;
    
    setup_audio_stream(channel);
    enable_audio_channel(channel);
}

void stop_audio_playback(int channel) {
    if (channel < 0 || channel >= MAX_AUDIO_CHANNELS) return;
    
    sound_engine.channels_active[channel] = false;
    sound_engine.audio_channels[channel].active = false;
    sound_engine.audio_channels[channel].finished = true;
    sound_engine.active_sounds--;
    
    disable_audio_channel(channel);
}

void set_master_volume(uint32_t volume) {
    if (volume > 100) volume = 100;
    sound_engine.master_volume = volume;
    update_hardware_volume();
}

uint32_t get_master_volume(void) {
    return sound_engine.master_volume;
}

void set_volume_for_type(sound_type_t type, uint32_t volume) {
    if (volume > 100) volume = 100;
    
    switch (type) {
        case SOUND_TYPE_SYSTEM:
            audio_mixer.system_volume = volume;
            break;
        case SOUND_TYPE_UI:
            audio_mixer.system_volume = volume;
            break;
        case SOUND_TYPE_NOTIFICATION:
            audio_mixer.notification_volume = volume;
            break;
        case SOUND_TYPE_WINDOW:
            audio_mixer.system_volume = volume;
            break;
        case SOUND_TYPE_MENU:
            audio_mixer.system_volume = volume;
            break;
        case SOUND_TYPE_SECURITY:
            audio_mixer.system_volume = volume;
            break;
        case SOUND_TYPE_MEDIA:
            audio_mixer.media_volume = volume;
            break;
        case SOUND_TYPE_COMMUNICATION:
            audio_mixer.communication_volume = volume;
            break;
    }
    
    update_mixer_settings();
}

float get_volume_for_sound_type(sound_type_t type) {
    uint32_t type_volume = 100;
    bool type_muted = false;
    
    switch (type) {
        case SOUND_TYPE_SYSTEM:
        case SOUND_TYPE_UI:
        case SOUND_TYPE_WINDOW:
        case SOUND_TYPE_MENU:
        case SOUND_TYPE_SECURITY:
            type_volume = audio_mixer.system_volume;
            type_muted = audio_mixer.system_muted;
            break;
        case SOUND_TYPE_NOTIFICATION:
            type_volume = audio_mixer.notification_volume;
            type_muted = audio_mixer.notification_muted;
            break;
        case SOUND_TYPE_MEDIA:
            type_volume = audio_mixer.media_volume;
            type_muted = audio_mixer.media_muted;
            break;
        case SOUND_TYPE_COMMUNICATION:
            type_volume = audio_mixer.communication_volume;
            type_muted = audio_mixer.communication_muted;
            break;
    }
    
    if (sound_engine.muted || type_muted) {
        return 0.0f;
    }
    
    return (float)(sound_engine.master_volume * type_volume) / 10000.0f;
}

void mute_master_volume(bool mute) {
    sound_engine.muted = mute;
    update_hardware_volume();
}

bool is_master_muted(void) {
    return sound_engine.muted;
}

void mute_sound_type(sound_type_t type, bool mute) {
    switch (type) {
        case SOUND_TYPE_SYSTEM:
        case SOUND_TYPE_UI:
        case SOUND_TYPE_WINDOW:
        case SOUND_TYPE_MENU:
        case SOUND_TYPE_SECURITY:
            audio_mixer.system_muted = mute;
            break;
        case SOUND_TYPE_NOTIFICATION:
            audio_mixer.notification_muted = mute;
            break;
        case SOUND_TYPE_MEDIA:
            audio_mixer.media_muted = mute;
            break;
        case SOUND_TYPE_COMMUNICATION:
            audio_mixer.communication_muted = mute;
            break;
    }
    
    update_mixer_settings();
}

void init_spatial_audio(void) {
    if (!sound_engine.spatial_audio_enabled) return;
    
    setup_hrtf_processing();
    init_room_simulation();
    configure_speaker_positions();
}

void apply_spatial_effects(int channel, float x, float y, float z) {
    if (channel < 0 || channel >= MAX_AUDIO_CHANNELS) return;
    if (!sound_engine.spatial_audio_enabled) return;
    
    audio_channel_t* audio_channel = &sound_engine.audio_channels[channel];
    audio_channel->position_x = x;
    audio_channel->position_y = y;
    audio_channel->position_z = z;
    
    calculate_hrtf_coefficients(channel);
    update_channel_processing(channel);
}

void update_audio_system(void) {
    for (int i = 0; i < MAX_AUDIO_CHANNELS; i++) {
        if (sound_engine.channels_active[i]) {
            update_audio_channel(i);
        }
    }
    
    process_audio_effects();
    update_spatial_audio();
    mix_audio_channels();
}

void update_audio_channel(int channel) {
    audio_channel_t* audio_channel = &sound_engine.audio_channels[channel];
    if (!audio_channel->active || !audio_channel->effect) return;
    
    audio_channel->position += sound_engine.buffer_size;
    
    if (audio_channel->position >= audio_channel->effect->data_size) {
        if (audio_channel->loop) {
            audio_channel->position = 0;
        } else {
            stop_audio_playback(channel);
        }
    }
}

void init_audio_hardware(void) {
    if (!init_audio_device()) {
        printf("Warning: Failed to initialize audio device\n");
        return;
    }
    
    configure_audio_buffers();
    setup_audio_interrupts();
    enable_audio_output();
    
    printf("Audio system initialized successfully\n");
}

bool init_audio_device(void) {
    device_t* audio_device = get_audio_device();
    if (!audio_device) return false;
    
    if (audio_device->driver && audio_device->driver->init) {
        return audio_device->driver->init(audio_device) == 0;
    }
    
    return false;
}

device_t* get_audio_device(void) {
    for (uint32_t i = 0; i < MAX_DEVICES; i++) {
        device_t* device = get_device_by_id(i);
        if (device && device->type == DEVICE_AUDIO && device->active) {
            return device;
        }
    }
    return NULL;
}

void shutdown_sound_system(void) {
    for (int i = 0; i < MAX_AUDIO_CHANNELS; i++) {
        if (sound_engine.channels_active[i]) {
            stop_audio_playback(i);
        }
    }
    
    unload_all_sound_effects();
    disable_audio_output();
    cleanup_audio_buffers();
    
    printf("Sound system shut down\n");
}

void unload_all_sound_effects(void) {
    unload_sound_effect(&system_sounds.startup);
    unload_sound_effect(&system_sounds.shutdown);
    unload_sound_effect(&system_sounds.login);
    unload_sound_effect(&system_sounds.logout);
    unload_sound_effect(&system_sounds.click);
    unload_sound_effect(&system_sounds.hover);
    unload_sound_effect(&system_sounds.focus);
    unload_sound_effect(&system_sounds.error);
    unload_sound_effect(&system_sounds.success);
    unload_sound_effect(&system_sounds.notification_default);
    unload_sound_effect(&system_sounds.notification_info);
    unload_sound_effect(&system_sounds.notification_warning);
    unload_sound_effect(&system_sounds.notification_error);
    unload_sound_effect(&system_sounds.notification_success);
    unload_sound_effect(&system_sounds.window_open);
    unload_sound_effect(&system_sounds.window_close);
    unload_sound_effect(&system_sounds.window_minimize);
    unload_sound_effect(&system_sounds.window_maximize);
    unload_sound_effect(&system_sounds.window_snap);
    unload_sound_effect(&system_sounds.menu_open);
    unload_sound_effect(&system_sounds.menu_close);
    unload_sound_effect(&system_sounds.menu_select);
    unload_sound_effect(&system_sounds.task_complete);
    unload_sound_effect(&system_sounds.device_connect);
    unload_sound_effect(&system_sounds.device_disconnect);
    unload_sound_effect(&system_sounds.security_alert);
    unload_sound_effect(&system_sounds.scan_complete);
    unload_sound_effect(&system_sounds.threat_detected);
}

void unload_sound_effect(sound_effect_t* effect) {
    if (effect && effect->data) {
        kfree(effect->data);
        effect->data = NULL;
        effect->loaded = false;
        effect->data_size = 0;
    }
}