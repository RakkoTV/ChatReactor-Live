/*
 * ChatReactor-Live - Main Implementation
 * Copyright (c) 2026 Ramiro Silva
 */

#include "chat-reactor-live.hpp"
#include "chat-parser.hpp"
#include "text-renderer.hpp"

// Plugin strings
static const char *crl_strings[] = {
    "ChatReactor-Live",
    "Interactive chat overlay with multi-platform support",
    "Platform",
    "Twitch",
    "YouTube",
    "Kick",
    "Max Messages",
    "Show Badges",
    "Show Avatars",
    "Font Size",
    "Scroll Speed",
    "Enable Animations",
    "Highlight Keywords",
    nullptr
};

const char *crl_get_name(void*) { return "ChatReactor-Live"; }

void *crl_create(obs_data_t *settings, obs_source_t *source) {
    auto data = new chat_reactor_data();
    data->source = source;
    data->max_messages = 50;
    data->show_badges = true;
    data->show_avatars = true;
    data->font_size = 24;
    data->scroll_speed = 50;
    data->enable_animations = true;
    data->width = 800;
    data->height = 600;
    strcpy(data->highlight_keywords, "");

    pthread_mutex_init(&data->mutex, nullptr);
    data->texrender = gs_texrender_create(GS_RGBA, GS_ZS_NONE);

    crl_update(data, settings);
    return data;
}

void crl_destroy(void *ptr) {
    auto data = (chat_reactor_data*)ptr;
    if (data) {
        pthread_mutex_destroy(&data->mutex);
        gs_texrender_destroy(data->texrender);
        delete data;
    }
}

void crl_update(void *ptr, obs_data_t *settings) {
    auto data = (chat_reactor_data*)ptr;
    pthread_mutex_lock(&data->mutex);

    const char *platform = obs_data_get_string(settings, "platform");
    if (platform) strncpy(data->platform, platform, 31);

    data->max_messages = obs_data_get_int(settings, "max_messages");
    data->show_badges = obs_data_get_bool(settings, "show_badges");
    data->show_avatars = obs_data_get_bool(settings, "show_avatars");
    data->font_size = obs_data_get_int(settings, "font_size");
    data->scroll_speed = obs_data_get_int(settings, "scroll_speed");
    data->enable_animations = obs_data_get_bool(settings, "enable_animations");

    const char *keywords = obs_data_get_string(settings, "highlight_keywords");
    if (keywords) strncpy(data->highlight_keywords, keywords, 1023);

    pthread_mutex_unlock(&data->mutex);
}

void crl_video_render(void *ptr, gs_effect_t *) {
    auto data = (chat_reactor_data*)ptr;
    if (!data) return;

    pthread_mutex_lock(&data->mutex);

    // Render chat messages
    // This would use gs_texrender and draw the chat overlay

    pthread_mutex_unlock(&data->mutex);
}

obs_properties_t *crl_properties(void*) {
    auto props = obs_properties_create();

    auto platform = obs_properties_add_list(props, "platform", "Platform",
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
    obs_property_list_add_string(platform, "Twitch", "twitch");
    obs_property_list_add_string(platform, "YouTube", "youtube");
    obs_property_list_add_string(platform, "Kick", "kick");

    obs_properties_add_int_slider(props, "max_messages", "Max Messages", 10, 200, 1);
    obs_properties_add_bool(props, "show_badges", "Show Badges");
    obs_properties_add_bool(props, "show_avatars", "Show Avatars");
    obs_properties_add_int_slider(props, "font_size", "Font Size", 12, 72, 1);
    obs_properties_add_int_slider(props, "scroll_speed", "Scroll Speed", 0, 100, 1);
    obs_properties_add_bool(props, "enable_animations", "Enable Animations");
    obs_properties_add_text(props, "highlight_keywords", "Highlight Keywords", OBS_TEXT_DEFAULT);

    return props;
}

void crl_defaults(obs_data_t *settings) {
    obs_data_set_default_string(settings, "platform", "twitch");
    obs_data_set_default_int(settings, "max_messages", 50);
    obs_data_set_default_bool(settings, "show_badges", true);
    obs_data_set_default_bool(settings, "show_avatars", true);
    obs_data_set_default_int(settings, "font_size", 24);
    obs_data_set_default_int(settings, "scroll_speed", 50);
    obs_data_set_default_bool(settings, "enable_animations", true);
    obs_data_set_default_string(settings, "highlight_keywords", "");
}

bool obs_module_load(void) {
    struct obs_source_info info = {};
    info.id = "chat_reactor_live_source";
    info.type = OBS_SOURCE_TYPE_INPUT;
    info.output_flags = OBS_SOURCE_VIDEO;
    info.get_name = crl_get_name;
    info.create = crl_create;
    info.destroy = crl_destroy;
    info.update = crl_update;
    info.video_render = crl_video_render;
    info.get_properties = crl_properties;
    info.get_defaults = crl_defaults;

    obs_register_source(&info);
    return true;
}

void obs_module_unload(void) {}

const char *obs_module_name(void) { return "ChatReactor-Live"; }
const char *obs_module_description(void) { return "Interactive chat overlay"; }

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("ChatReactorLive", "en-US")
