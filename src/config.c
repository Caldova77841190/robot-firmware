#include "config.h"

#include "hal.h"

#include <string.h>

typedef struct {
    char robot_id[16];
    char pairing_token[32];
} RobotConfig;

static RobotConfig cfg;

void config_init(void)
{
    strcpy(cfg.robot_id, "rb-porter-01");
    cfg.pairing_token[0] = '\0';
}

void config_set_pairing_token(const char *token)
{
    if (!token) {
        return;
    }
    size_t len = strlen(token);
    if (len >= sizeof(cfg.pairing_token)) {
        len = sizeof(cfg.pairing_token) - 1;
    }
    memcpy(cfg.pairing_token, token, len);
    cfg.pairing_token[len] = '\0';
    hal_flash_write("pairing", cfg.pairing_token, len + 1);
}

const char *config_pairing_token(void)
{
    return cfg.pairing_token;
}
