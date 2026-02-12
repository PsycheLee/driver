/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#ifndef KA_NET_PUB_H
#define KA_NET_PUB_H

#include <stdbool.h>

#include "ka_type.h"
#include "ka_common_pub.h"

enum ka_gro_result {
    KA_GRO_MERGED,
    KA_GRO_MERGED_FREE,
    KA_GRO_HELD,
    KA_GRO_NORMAL,
    KA_GRO_DROP,
    KA_GRO_CONSUMED,
    KA_GRO_INVAILD,
    KA_GRO_RES_MAX = KA_GRO_INVAILD,
};
typedef enum ka_gro_result ka_gro_result_t;

enum ka_skb_free_reason {
    KA_SKB_REASON_CONSUMED,
    KA_SKB_REASON_DROPPED,
    KA_SKB_REASON_MAX,
};
typedef enum ka_skb_free_reason ka_skb_free_reason_t;

typedef struct list_head ka_list_head_t;
typedef struct phy_device ka_phy_device_t;

typedef struct msghdr ka_msghdr_t;
typedef struct neighbour ka_neighbour_t;
typedef struct ifreq ka_ifreq_t;
typedef struct iov_iter ka_iov_iter_t;
typedef struct rdma_cgroup ka_rdma_cgroup_t;
typedef struct rdmacg_device ka_rdmacg_device_t;
typedef struct mdio_device ka_mdio_device_t;
typedef struct netdev_hw_addr_list ka_netdev_hw_addr_list_t;
typedef struct ethtool_link_ksettings ka_ethtool_link_ksettings_t;

typedef struct sock ka_sock_t;
typedef struct net ka_net_t;
typedef struct net_device ka_net_device_t;
typedef struct netdev_queue ka_netdev_queue_t;
typedef struct sk_buff ka_sk_buff_t;
typedef struct sk_buff_head ka_sk_buff_head_t;
typedef struct napi_struct ka_napi_struct_t;

typedef struct dst_entry ka_dst_entry_t;
typedef struct in_device ka_in_device_t;
typedef struct nlmsghdr ka_nlmsghdr_t;
typedef struct netlink_ext_ack ka_netlink_ext_ack_t;
typedef struct netlink_kernel_cfg ka_netlink_kernel_cfg_t;
typedef struct netlink_dump_control ka_netlink_dump_control_t;

typedef struct in6_addr ka_in6_addr_t;
typedef struct inet6_dev ka_inet6_dev_t;

#ifdef CONFIG_CGROUP_RDMA
enum ka_rdmacg_resource_type {
    KA_RDMACG_RESOURCE_HCA_HANDLE,
    KA_RDMACG_RESOURCE_HCA_OBJECT,
    KA_RDMACG_RESOURCE_MAX,
};

int ka_net_rdmacg_try_charge(ka_rdma_cgroup_t **rdmacg, ka_rdmacg_device_t *device,
    enum ka_rdmacg_resource_type index);
int ka_net_rdmacg_uncharge(ka_rdma_cgroup_t *cg, ka_rdmacg_device_t *device,
    enum ka_rdmacg_resource_type index);
void ka_net_rdmacg_register_device(ka_rdmacg_device_t *device);
void ka_net_rdmacg_unregister_device(ka_rdmacg_device_t *device);
#endif

int ka_net_mdiobus_register(ka_mii_bus_t *bus);
void ka_net_mdiobus_unregister(ka_mii_bus_t *bus);
int ka_net_mdiobus_register_device(ka_mdio_device_t *mdiodev);
int ka_net_mdiobus_unregister_device(ka_mdio_device_t *mdiodev);
ka_phy_device_t *ka_net_mdiobus_get_phy(ka_mii_bus_t *bus, int addr);
int ka_net_mdiobus_read(ka_mii_bus_t *bus, int addr, u32 regnum);
int ka_net_mdiobus_read_nested(ka_mii_bus_t *bus, int addr, u32 regnum);
int ka_net_mdiobus_write(ka_mii_bus_t *bus, int addr, u32 regnum, u16 val);
int ka_net_mdiobus_write_nested(ka_mii_bus_t *bus, int addr, u32 regnum, u16 val);
int ka_net_phy_ethtool_ksettings_set(ka_phy_device_t *phydev, const ka_ethtool_link_ksettings_t *cmd);
void ka_net_phy_ethtool_ksettings_get(ka_phy_device_t *phydev, ka_ethtool_link_ksettings_t *cmd);
int ka_net_phy_mii_ioctl(ka_phy_device_t *phydev, ka_ifreq_t *ifr, int cmd);
int ka_net_phy_start_aneg(ka_phy_device_t *phydev);
int ka_net_phy_start_interrupts(ka_phy_device_t *phydev);
int ka_net_phy_stop_interrupts(ka_phy_device_t *phydev);
void ka_net_phy_start(ka_phy_device_t *phydev);
void ka_net_phy_stop(ka_phy_device_t *phydev);
void ka_net_phy_disconnect(ka_phy_device_t *phydev);
int ka_net_genphy_restart_aneg(ka_phy_device_t *phydev);
int ka_net_skb_copy_datagram_iter(const ka_sk_buff_t *skb, int offset, ka_iov_iter_t *to, int len);
int ka_net_skb_copy_datagram_from_iter(ka_sk_buff_t *skb, int offset, ka_iov_iter_t *from, int len);
int ka_net_skb_copy_and_csum_datagram_msg(ka_sk_buff_t *skb, int hlen, ka_msghdr_t *msg);

int __ka_net_ethtool_get_link_ksettings(ka_net_device_t *dev, ka_ethtool_link_ksettings_t *link_ksettings);

void ka_net_neigh_destroy(ka_neighbour_t *neigh);
int ka_net_neigh_event_send(ka_neighbour_t *neigh, ka_sk_buff_t *skb);

ka_net_device_t *ka_net_dev_get_by_name(ka_net_t *net, const char *name);
ka_net_device_t *ka_net_dev_get_by_name_rcu(ka_net_t *net, const char *name);
ka_net_device_t *ka_net_dev_get_by_index(ka_net_t *net, int ifindex);
ka_net_device_t *ka_net_dev_get_by_index_rcu(ka_net_t *net, int ifindex);
int ka_net_register_netdevice_notifier(void *nb);
int ka_net_unregister_netdevice_notifier(void *nb);
int ka_net_netif_set_xps_queue(ka_net_device_t *dev, const ka_cpumask_t *mask, u16 index);
void ka_net_netdev_reset_tc(ka_net_device_t *dev);
int ka_net_netdev_set_tc_queue(ka_net_device_t *dev, u8 tc, u16 count, u16 offset);
int ka_net_netdev_set_num_tc(ka_net_device_t *dev, u8 num_tc);
int ka_net_netif_set_real_num_tx_queues(ka_net_device_t *dev, unsigned int txq);
int ka_net_netif_set_real_num_rx_queues(ka_net_device_t *dev, unsigned int rxq);
void ka_net_netif_schedule_queue(ka_netdev_queue_t *txq);
void ka_net_netif_tx_wake_queue(ka_netdev_queue_t *dev_queue);
void ka_net_dev_kfree_skb_any(ka_sk_buff_t *skb);
int ka_net_skb_checksum_help(ka_sk_buff_t *skb);
void ka_net_napi_gro_flush(ka_napi_struct_t *napi, bool flush_old);
ka_gro_result_t ka_net_napi_gro_receive(ka_napi_struct_t *napi, ka_sk_buff_t *skb);
void __ka_net_napi_schedule(ka_napi_struct_t *n);
bool ka_net_napi_schedule_prep(ka_napi_struct_t *n);
void __ka_net_napi_schedule_irqoff(ka_napi_struct_t *n);
bool ka_net_napi_complete_done(ka_napi_struct_t *n, int work_done);
void ka_net_netif_napi_del(ka_napi_struct_t *napi);
void ka_net_napi_disable(ka_napi_struct_t *n);
bool ka_net_netdev_has_upper_dev_all_rcu(ka_net_device_t *dev, ka_net_device_t *upper_dev);
ka_net_device_t *ka_net_netdev_master_upper_dev_get_rcu(ka_net_device_t *dev);
void ka_net_netif_tx_stop_all_queues(ka_net_device_t *dev);
int ka_net_register_netdevice(ka_net_device_t *dev);
int ka_net_register_netdev(ka_net_device_t *dev);
void ka_net_free_netdev(ka_net_device_t *dev);
void ka_net_synchronize_net(void);
void ka_net_unregister_netdevice_queue(ka_net_device_t *dev, ka_list_head_t *head);
void ka_net_unregister_netdevice_many(ka_list_head_t *head);
void ka_net_unregister_netdev(ka_net_device_t *dev);

void ka_net_rtnl_lock(void);
int ka_net_rtnl_lock_killable(void);
void ka_net_rtnl_unlock(void);

ka_sk_buff_t *ka_net_alloc_skb(unsigned int size, unsigned int gfp_mask);
ka_sk_buff_t *ka_net_netdev_alloc_skb(ka_net_device_t *dev, unsigned int len);
ka_sk_buff_t *ka_net_napi_alloc_skb(ka_napi_struct_t *napi, unsigned int len);
void ka_net_skb_add_rx_frag(ka_sk_buff_t *skb, int i, ka_page_t *page, int off, int size, unsigned int truesize);
void ka_net_kfree_skb(ka_sk_buff_t *skb);
void ka_net_kfree_skb_list(ka_sk_buff_t *segs);
void ka_net_consume_skb(ka_sk_buff_t *skb);
void ka_net_skb_copy_header(ka_sk_buff_t *new_skb, const ka_sk_buff_t *old_skb);
ka_sk_buff_t *ka_net_skb_copy(const ka_sk_buff_t *skb, unsigned int gfp_mask);
int ka_net_pskb_expand_head(ka_sk_buff_t *skb, int nhead, int ntail, unsigned int gfp_mask);
ka_sk_buff_t *ka_net_skb_copy_expand(const ka_sk_buff_t *skb, int newheadroom, int newtailroom, unsigned int priority);
void *ka_net_skb_put(ka_sk_buff_t *skb, unsigned int len);
void *ka_net_skb_push(ka_sk_buff_t *skb, unsigned int len);
void *ka_net_skb_pull(ka_sk_buff_t *skb, unsigned int len);
void ka_net_skb_trim(ka_sk_buff_t *skb, unsigned int len);
int ka_net_skb_copy_bits(const ka_sk_buff_t *skb, int offset, void *to, int len);
__wsum ka_net_skb_copy_and_csum_bits(const ka_sk_buff_t *skb, int offset, u8 *to, int len, __wsum csum);
void ka_net_skb_copy_and_csum_dev(const ka_sk_buff_t *skb, u8 *to);
ka_sk_buff_t *ka_net_skb_dequeue(ka_sk_buff_head_t *list);
ka_sk_buff_t *ka_net_skb_dequeue_tail(ka_sk_buff_head_t *list);
void ka_net_skb_queue_purge(ka_sk_buff_head_t *list);
void ka_net_skb_queue_tail(ka_sk_buff_head_t *list, ka_sk_buff_t *newsk);
void ka_net_kfree_skb_partial(ka_sk_buff_t *skb, bool head_stolen);

void ka_net_dst_release(ka_dst_entry_t *dst);
void ka_net_dst_release_immediate(ka_dst_entry_t *dst);

#ifndef _HAVE_ARCH_IPV6_CSUM
unsigned short ka_net_csum_ipv6_magic(const ka_in6_addr_t *saddr, const ka_in6_addr_t *daddr,
    unsigned int len, u8 proto, __wsum csum);
#endif
int ka_net_ipv6_skip_exthdr(const ka_sk_buff_t *skb, int start, u8 *nexthdrp, unsigned short *frag_offp);
int ka_net_ipv6_addr_type(const ka_in6_addr_t *addr);
int ka_net_register_inet6addr_notifier(void *nb);
int ka_net_unregister_inet6addr_notifier(void *nb);
void ka_net_in6_dev_finish_destroy(ka_inet6_dev_t *idev);
int ka_net_ip6_dst_hoplimit(ka_dst_entry_t *dst);

ka_net_device_t *ka_net_vlan_dev_real_dev(const ka_net_device_t *dev);
u16 ka_net_vlan_dev_vlan_id(const ka_net_device_t *dev);
void ka_net_netif_carrier_on(ka_net_device_t *dev);
void ka_net_netif_carrier_off(ka_net_device_t *dev);
u32 ka_net_eth_get_headlen(const ka_net_device_t *dev, void *data, unsigned int len);
unsigned short ka_net_eth_type_trans(ka_sk_buff_t *skb, ka_net_device_t *dev);
void ka_net_ether_setup(ka_net_device_t *dev);
ka_net_device_t *ka_net_alloc_etherdev_mqs(int sizeof_priv, unsigned int txqs, unsigned int rxqs);
bool ka_net_netlink_ns_capable(const ka_sk_buff_t *skb, void *user_ns, int cap);
bool ka_net_netlink_capable(const ka_sk_buff_t *skb, int cap);
int ka_net_netlink_unicast(ka_sock_t *ssk, ka_sk_buff_t *skb, u32 portid, int nonblock);
int ka_net_netlink_broadcast(ka_sock_t *ssk, ka_sk_buff_t *skb, u32 portid, u32 group, unsigned int allocation);
ka_sock_t *ka_net_netlink_kernel_create(struct net *net, int unit, ka_netlink_kernel_cfg_t *cfg);
void ka_net_netlink_kernel_release(ka_sock_t *sk);
ka_nlmsghdr_t *ka_net_nlmsg_put(ka_sk_buff_t *skb, u32 portid, u32 seq, int type, int len, int flags);
int ka_net_netlink_dump_start(ka_sock_t *ssk, ka_sk_buff_t *skb, const ka_nlmsghdr_t *nlh,
    ka_netlink_dump_control_t *control);
void ka_net_netlink_ack(ka_sk_buff_t *in_skb, ka_nlmsghdr_t *nlh, int err, const ka_netlink_ext_ack_t *extack);
ka_net_device_t *ka_net_ip_dev_find(ka_net_t *net, __be32 addr);
int ka_net_register_inetaddr_notifier(void *nb);
int ka_net_unregister_inetaddr_notifier(void *nb);
void ka_net_ip_mc_inc_group(ka_in_device_t *in_dev, __be32 addr);
void ka_net_inet_get_local_port_range(ka_net_t *net, int *low, int *high);


typedef struct nlattr ka_nlattr_t;
typedef struct sk_buff ka_sk_buff_t;
ka_nlattr_t *ka_base_alloc_struct_nlattr(unsigned int gfp);
void ka_base_free_struct_nlattr(ka_nlattr_t *nla);
unsigned long ka_base_nla_strlcpy(char *dst, const ka_nlattr_t *nla, unsigned long dstsize);
ka_sk_buff_t *ka_base_alloc_struct_sk_buff(unsigned int gfp);
void ka_base_free_struct_sk_buff(ka_sk_buff_t *skb);
int ka_base_nla_put(ka_sk_buff_t *skb, int attrtype, int attrlen, const void *data);
int ka_base_nla_put_64bit(ka_sk_buff_t *skb, int attrtype, int attrlen, const void *data, int padattr);
int ka_base_nla_put_nohdr(ka_sk_buff_t *skb, int attrlen, const void *data);
#endif

