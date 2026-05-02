#pragma once
#include "chat-reactor-live.hpp"

void render_chat_message(chat_reactor_data *data, const chat_message *msg, int y);
void create_chat_texture(chat_reactor_data *data);
