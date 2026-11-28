#include "TopicsManager.h"

String TOPIC_RAW;
String TOPIC_STATUS;

void initializeTopics(const String& clientId)
{
    String base = "acquaceg/devices/" + clientId;

    TOPIC_RAW = base + "/sensors/raw";
    TOPIC_STATUS = base + "/status";
}