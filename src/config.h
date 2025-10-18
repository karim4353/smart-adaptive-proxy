#ifndef CONFIG_H
#define CONFIG_H

#define DEFAULT_LISTEN "0.0.0.0"
#define DEFAULT_PORT 15000
#define BACKEND_HOST "127.0.0.1"
#define BACKEND_PORT 16000

// buffer sizes (defaults, adjustable at runtime)
#define BUF_SIZE 4096
#define CTRL_PORT 17000 // UDP port for radio metrics (simulator feeds here)

// TODO: security: move sensitive defaults out of code into runtime config and HSM/KMS
#endif
