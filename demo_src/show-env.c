#include "logger.h"

#include <stdlib.h>

int main(int argc, char **argv, char **env) {
    LOG_WARN("ARGUMENTS\n");
    for (int i = 0; i < argc; ++i) {
        LOG_INFO("argv[%d]: %s\n", i, argv[i]);
    }

    LOG_WARN_RAW("\n");

    LOG_WARN("ENV\n");
    char **q = env;
    while (*q != NULL) {
        LOG_INFO("%s\n", *q);
        ++q;
    }

    LOG_WARN_RAW("\n");

    char *mi_var = getenv("MI_VAR");

    if (mi_var == NULL)
        LOG_WARN("MI_VAR es NULL\n");
    else
        LOG_INFO("MI_VAR = %s\n", mi_var);

    return 0;
}
