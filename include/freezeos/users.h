#ifndef FREEZEOS_USERS_H
#define FREEZEOS_USERS_H

typedef enum {
    USER_ROLE_USER,
    USER_ROLE_ROOT
} user_role_t;

void users_login(void);
const char *users_get_name(void);
user_role_t users_get_role(void);
int users_is_root(void);

#endif