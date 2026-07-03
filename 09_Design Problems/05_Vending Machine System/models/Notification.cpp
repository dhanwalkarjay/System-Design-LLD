#include <iostream>
#include "../constants/NotificationType.h"

using namespace std;

class Notification {
    string content;
    int notificationType;
    NotificationType type;
    time_t timestamp;
};