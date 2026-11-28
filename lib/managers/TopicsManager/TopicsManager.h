#ifndef TOPICS_MANAGER_H
#define TOPICS_MANAGER_H

#include <Arduino.h>

extern String TOPIC_RAW;
extern String TOPIC_STATUS;

void initializeTopics(const String& clientId);

#endif