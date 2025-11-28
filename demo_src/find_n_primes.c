#include "logger.h"

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

int8_t is_prime(unsigned long long);

int main(int argc, char **argv) {
    if (argc != 2)
        LOG_FATAL(1, "USE: %s <n_primes>\n", argv[0]);

    if (argv[1][0] == '-')
        LOG_FATAL(2, "The number must be positive\n");

    errno = 0;
    char *endptr;
    unsigned long primes_num = strtoul(argv[1], &endptr, 10);

    if (*endptr != '\0') {
        switch (errno) {
        case EINVAL:
            LOG_FATAL(3, "A number must be provided, not \"%s\"\n", argv[1]);
        case ERANGE:
            LOG_FATAL(4, "The number is out of range\n");
        default:
            LOG_FATAL(5, "Bad number\n");
        }
    }

    unsigned long found = 0;
    unsigned long long i = 2;

    LOG_INFO("Primes:\n");

    while (found < primes_num) {
        if (is_prime(i)) {
            LOG_INFO_RAW(" %10llu", i);
            ++found;
            if (found % 8 == 0)
                LOG_INFO_RAW("\n");
        }

        ++i;
    }

    if (found % 8 != 0)
        LOG_INFO_RAW("\n");

    return 0;
}

int8_t is_prime(unsigned long long candidate) {
    LOG_TRACE("Checking prime %llu\n", candidate);
    for (unsigned long long i = 2; i < candidate; ++i) {
        if (candidate % i == 0)
            return 0;
    }

    return 1;
}
