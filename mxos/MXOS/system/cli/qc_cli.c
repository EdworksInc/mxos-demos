#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#include "qc_cli.h"

#define CMD_MAX_NUM 10
#define CMD_ARG_MAX_NUM 8
#define CMD_BUF_SIZE 256

#define CR_CHAR '\r'
#define LF_CHAR '\n'

static const qc_cli_cmd_t *qc_cli_cmds_list[CMD_MAX_NUM];
static uint32_t qc_cli_cmds_num;
static qc_cli_if_t *qc_cli_if;

static char qc_cli_read_char(void)
{
    return qc_cli_if->read_char();
}

static void qc_cli_write(const char *ch, uint32_t n)
{
    while (n--)
    {
        if(qc_cli_if->write_char == NULL)
        {
            printf("write_char is NULL!!!\r\n");
        }
        qc_cli_if->write_char(*ch++);
    }
}

int qc_cli_cmd_add(qc_cli_cmd_t *hdl)
{
    int i;

    for (i = 0; i < qc_cli_cmds_num; i++)
    {
        if (qc_cli_cmds_list[i] == hdl)
            return 0;
    }
    if (i >= CMD_MAX_NUM)
        return -1;

    qc_cli_cmds_list[qc_cli_cmds_num++] = hdl;

    printf("qc_cli_cmds_num:%ld\r\n", qc_cli_cmds_num);
    return 0;
}

int qc_cli_cmd_del(qc_cli_cmd_t *hdl)
{
    int i;

    for (i = 0; i < qc_cli_cmds_num; i++)
    {
        if (qc_cli_cmds_list[i] == hdl)
        {
            qc_cli_cmds_num--;
            int remain_cmds = qc_cli_cmds_num - i;
            if (remain_cmds > 0)
            {
                memmove(&qc_cli_cmds_list[i], &qc_cli_cmds_list[i + 1], remain_cmds * sizeof(struct qc_cli_cmd_t *));
            }
            qc_cli_cmds_list[qc_cli_cmds_num] = NULL;
            return 0;
        }
    }

    return -1;
}

int qc_cli_cmds_add(qc_cli_cmd_t *hdl, uint32_t n)
{
    while (n--)
    {
        if (qc_cli_cmd_add(hdl++) != 0)
            return -1;
    }

    return 0;
}

int qc_cli_cmds_del(qc_cli_cmd_t *hdl, uint32_t n)
{
    while (n--)
    {
        if (qc_cli_cmd_del(hdl++) != 0)
            return -1;
    }

    return 0;
}

/*
return code:
argc
*/
static int qc_cli_args_delim(char *line, char **argv)
{
    int i;

    for (i = 0; i < CMD_ARG_MAX_NUM; i++)
    {
        if ((argv[i] = strtok(line, " ")) == NULL)
            break;
        if (i == 0)
            line = NULL;
    }

    return i;
}

static void qc_cli_parse(int argc, char *argv[])
{
    if (argc == 0)
        return;

    for (int i = 0; i < qc_cli_cmds_num; i++)
    {
        if (strcmp(argv[0], qc_cli_cmds_list[i]->name) == 0)
        {
            qc_cli_cmds_list[i]->func(argc, argv);
            return;
        }
    }

    qc_cli_printf("%s: command not found\r\n", argv[0]);
}

/*
return code:
<0: no line
=0: empty line
>0: command line
*/
static int qc_cli_getline(char *line, int size)
{
    static int i = 0;
    int rc = -1;
    const char *echoback = "\x08 \x08";

    for (;;)
    {
        line[i] = qc_cli_read_char();

        if (line[i] == '#')
        {
            printf("ingore #\r\n");
            continue;
        }

        if (line[i] == LF_CHAR)
            continue;

        if (line[i] == CR_CHAR)
        { /* end of input line */
            line[i] = '\0';
            rc = i;
            goto exit;
        }

        if ((line[i] == 0x08) || /* backspace */
            (line[i] == 0x7f))
        { /* DEL */
            if (i > 0)
            {
                i--;
                qc_cli_write(echoback, 3);
            }
            continue;
        }

        if (line[i] == '\t')
            continue;

        qc_cli_write(&line[i], 1);

        if (i++ >= size)
        {
            rc = -1;
            goto exit;
        }
    }

exit:
    qc_cli_printf("\r\n");
    i = 0;
    return rc;
}

void qc_cli_init(qc_cli_if_t *interface)
{
    qc_cli_if = interface;
}

void qc_cli_loop_run(void)
{
    char *argv[CMD_ARG_MAX_NUM];
    static char cmd_buf[CMD_BUF_SIZE];

    while (1)
    {
        if (qc_cli_getline(cmd_buf, CMD_BUF_SIZE) >= 0)
        {
            qc_cli_parse(qc_cli_args_delim(cmd_buf, argv), argv);
        }
    }
}

void qc_cli_putc(char ch)
{
    qc_cli_if->write_char(ch);
}

int qc_cli_printf(const char *format, ...)
{
    static char printbuf[256];
    va_list ap;

    va_start(ap, format);
    int n = vsnprintf(printbuf, sizeof(printbuf), format, ap);
    va_end(ap);

    if (n > 0)
        qc_cli_write(printbuf, n);

    return n;
}
