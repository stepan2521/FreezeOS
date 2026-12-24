#ifndef SNOWLIB_CTYPE_H
#define SNOWLIB_CTYPE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

int isalnum(int n);
int isalpha(int n);
int isblank(int n);
int iscntrl(int n);
int isdigit(int n);
int isgraph(int n);
int islower(int n);
int isupper(int n);
int isprint(int n);
int ispunct(int n);
int isspace(int n);
int isxdigit(int n);

int tolower(int n);
int toupper(int n);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SNOWLIB_CTYPE_H */
