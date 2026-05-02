#pragma once
#include "chat-reactor-live.hpp"

bool parse_chat_message(const char *json, chat_message *msg);
void connect_to_platform(chat_reactor_data *data);
void disconnect_from_platform(chat_reactor_data *data);
