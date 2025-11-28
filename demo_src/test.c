#include "logger.h"

int main() {
    LOG_TRACE("Hola mundo\n");
    LOG_TRACE("y = %d", 5);
    LOG_TRACE_RAW(", z = %d\n", 8);

    LOG_DEBUG("Hola mundo\n");
    LOG_DEBUG("y = %d", 5);
    LOG_DEBUG_RAW(", z = %d\n", 8);

    LOG_INFO("Hola mundo\n");
    LOG_INFO("y = %d", 5);
    LOG_INFO_RAW(", z = %d\n", 8);

    LOG_WARN("Hola mundo\n");
    LOG_WARN("y = %d", 5);
    LOG_WARN_RAW(", z = %d\n", 8);

    LOG_ERROR("Hola mundo\n");
    LOG_ERROR("y = %d", 5);
    LOG_ERROR_RAW(", z = %d\n", 8);

    LOG_FATAL(1, "Hola mundo\n");
    LOG_FATAL(2, "y = %d\n", 5);
    LOG_FATAL_RAW(3, ", z = %d\n", 8);

    return 0;
}
