#include "log.h"

void initLog() {
    if (CURRENT_LOG_LEVEL > DISABLED) {
        std::ofstream log(LOG_FILE, std::ios_base::out);
    }
}