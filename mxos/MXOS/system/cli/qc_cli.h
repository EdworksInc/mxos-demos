#ifndef _QC_CLI_H
#define _QC_CLI_H

#include <stdint.h>

typedef struct
{
    void (*write_char)(char ch);
    char (*read_char)(void);
} qc_cli_if_t;

typedef struct
{
    const char *name;
    const char *help;
    void (*func)(int argc, char *argv[]);
} qc_cli_cmd_t;

void qc_cli_init(qc_cli_if_t *interface);
void qc_cli_loop_run(void);
int qc_cli_cmd_add(qc_cli_cmd_t *hdl);
int qc_cli_cmd_del(qc_cli_cmd_t *hdl);
int qc_cli_cmds_add(qc_cli_cmd_t *hdl, uint32_t n);
int qc_cli_cmds_del(qc_cli_cmd_t *hdl, uint32_t n);
void qc_cli_putc(char ch);
int qc_cli_printf(const char *format, ...);

#endif
