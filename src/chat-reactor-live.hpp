/*
 * ChatReactor-Live for OBS Studio
 * Interactive chat overlay with animations and multi-platform support
 * Copyright (c) 2026 Ramiro Silva - GPL-3.0
 */

#pragma once

#include <obs-module.h>
#include <vector>
#include <string>
#include <map>

#define PLUGIN_NAME "ChatReactor-Live"
#define MAX_MESSAGES 100
#define MAX_MESSAGE_LEN 500

// Chat message
struct chat_message {
    char username[64];
    char text[MAX_MESSAGE_LEN];
    uint64_t timestamp;
    int color;
    bool is_sub;
    bool is_mod;
    bool is_highlighted;
};

// Plugin data
struct chat_reactor_data {
    obs_source_t *source;

    // Settings
    char platform[32];  // twitch, youtube, kick
    int max_messages;
    bool show_badges;
    bool show_avatars;
    int font_size;
    int scroll_speed;
    bool enable_animations;
    char highlight_keywords[1024];

    // Chat messages
    std::vector<chat_message> messages;
    pthread_mutex_t mutex;

    // Platform-specific data
    void *platform_data;

    // Rendering
    gs_texrender_t *texrender;
    uint32_t width;
    uint32_t height;
};

extern const char *crl_get_name(void*);
extern void *crl_create(obs_data_t*, obs_source_t*);
extern void crl_destroy(void*);
extern void crl_update(void*, obs_data_t*);
extern void crl_video_render(void*, gs_effect_t*);
extern obs_properties_t *crl_properties(void*);
extern void crl_defaults(obs_data_t*);
