// Copyright (C) 2026, Firewall Mode Extension
//
// WifiNetworks.h: which of the saved WiFi networks to try next. RTNode can
// know several networks and joins one at a time. Pure logic, with no Arduino
// calls, so tests/native/test_wifi_networks.cpp covers it; Remote.h stores
// the networks and does the joining.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

#ifndef WIFI_NETWORKS_H
#define WIFI_NETWORKS_H

#include <stdint.h>

// Network 1 is the WiFi network RTNode has always had, in its old EEPROM
// place, so official firmware and rnodeconf still find it. Networks 2 and up
// are kept in NVS.
#define WIFI_NETWORK_COUNT 4

// Networks are tried in their saved order, one per try, round and round. A
// network that was joined and then lost gets one more try before the others.
class WifiRotation {
public:
    // saved: bit n set when network n (from 0) has a name.
    void begin(uint8_t saved) {
        _saved = saved;
        _joined = false;
        _current = 0;
        if (_saved != 0 && !has(0)) { advance(); }
    }

    // Call while WiFi is connected.
    void joined() { _joined = true; }

    // Call before each new try. Returns the network to try.
    uint8_t retry() {
        if (_joined) { _joined = false; }
        else         { advance(); }
        return _current;
    }

    uint8_t current() const { return _current; }

private:
    bool has(uint8_t n) const { return (_saved >> n) & 1; }

    void advance() {
        for (uint8_t step = 1; step <= WIFI_NETWORK_COUNT; step++) {
            uint8_t n = (_current + step) % WIFI_NETWORK_COUNT;
            if (has(n)) { _current = n; return; }
        }
    }

    uint8_t _saved = 0;
    uint8_t _current = 0;
    bool    _joined = false;
};

#endif // WIFI_NETWORKS_H
