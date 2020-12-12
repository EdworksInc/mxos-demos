#ifndef _MXOS_NETWORK_BYPASS_H_
#define _MXOS_NETWORK_BYPASS_H_
#include "stdint.h"

enum {
    STATION_IDX=0,
    SOFTAP_IDX=1,
};

struct pbuf {
  /** next pbuf in singly linked pbuf chain */
  struct pbuf *next;

  /** pointer to the actual data in the buffer */
  void *payload;

  /**
   * total length of this buffer and all next buffers in chain
   * belonging to the same packet.
   *
   * For non-queue packet chains this is the invariant:
   * p->tot_len == p->len + (p->next? p->next->tot_len: 0)
   */
  uint16_t tot_len;

  /** length of this buffer */
  uint16_t len;

  /** pbuf_type as uint8_t instead of enum to save space */
  uint8_t /*pbuf_type*/ type;

  /** misc flags */
  uint8_t flags;

  /**
   * the reference count always equals the number of pointers
   * that refer to this pbuf. This can be pointers from an application,
   * the stack itself, or pbuf->next pointers from a chain.
   */
  uint16_t ref;
};

/*
* In network bypass mode, the wifi module only RX/TX ethernet data, no TCPIP stack.
*/

/**
 * @brief set wifi module work in bypass mode
 * @param enable 1=in bypass mode; 0=tcpip mode
 * This function must be called before mwifi_connect. It can't switch work mode after wifi is stated. 
 * @return 0
 */
int set_network_bypass_mode(int enable);

/**
 * @brief check wifi module is in bypass mode or not
 * @return 0=tcpip mode; 1=bypass mode.
 */
int is_network_bypass_mode(void);

/**
 * @brief send out ethernet data by wifi module
 * @param idx: 0=station interface; 1=softap interface.
 * @param p: The output ethernet data buffer
 * @return 0
 */
int netlink_output(int idx, struct pbuf*p);

/**
 * @brief user callback function. use this function to receive ethernet data
 * @param idx: 0=station interface; 1=softap interface.
 * @param p: The input ethernet data buffer. 
 * @return 0=success, user must pbuf_free(p); other=fail, user DO NOT pbuf_free(p)
 */
int netlink_input(int idx, struct pbuf*p);
#endif
