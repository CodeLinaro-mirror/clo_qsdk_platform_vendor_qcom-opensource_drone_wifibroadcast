/*
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 */

#ifndef __WIFIBROADCAST_IEEE80211_SADA_HEADER_HPP__
#define __WIFIBROADCAST_IEEE80211_SADA_HEADER_HPP__

#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <resolv.h>
#include <cstring>
#include <utime.h>
#include <unistd.h>
#include <getopt.h>
#include <endian.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <endian.h>
#include <string>
#include <vector>
#include <array>
#include <iostream>
#include <linux/netlink.h>

#define CONFIG_IEEE80211_SADA     1
#define ETH_CHANID_OFFSET   8
#define ETH_PRO_OFFSET      12

class Ieee80211_SADA_Header {
 public:
  static constexpr const auto SRC_MAC_LASTBYTE = 11;
  static constexpr auto SIZE_BYTES = 14;
  std::array<uint8_t, SIZE_BYTES> data = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, // receiver is broadcast
    0x13, 0x22, 0x33, 0x44, 0x55, 0x66, // last four bytes will be replaced by channel_id
    0x00, 0x00,                         // protocol
  };

  struct llc_header {
    uint8_t dsap;
    uint8_t ssap;
    uint8_t control;
    uint8_t org_code[3];
    uint16_t ether_type;
  } __attribute__ ((packed));

  static constexpr auto LLC_SIZE = sizeof(struct llc_header);

  // default constructor
  Ieee80211_SADA_Header() = default;

  const uint8_t *getData() const {
    return data.data();
  }
  constexpr std::size_t getSize() const {
    return data.size();
  }
  constexpr std::size_t getllcSize() const {
    return sizeof(struct llc_header);
  }
  void writeParams(const uint8_t radioPort) {
    data[SRC_MAC_LASTBYTE] = radioPort;
  }

}__attribute__ ((packed));

#endif
