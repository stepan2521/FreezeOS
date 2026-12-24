#ifndef FREEZEOS_SHELL_CMDS
#define FREEZEOS_SHELL_CMDS

void shell_help(void);
void shell_about(void);
void shell_version(void);
void shell_whoami(void);
void shell_reboot(void);
void shell_shutdown(void);
void shell_echo(const char *text);

#endif