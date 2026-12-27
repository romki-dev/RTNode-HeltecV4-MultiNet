// Host-side tests for WifiNetworks.h: the order the saved WiFi networks are
// tried in.

#include "../../WifiNetworks.h"

#include <cstdio>

static int failures = 0;

static void expect(const char* what, int got, int want) {
    if (got != want) {
        std::printf("FAIL %s: got %d, want %d\n", what, got, want);
        failures++;
    }
}

int main() {
    WifiRotation r;

    // One network: always that one, as before there were several.
    r.begin(0b0001);
    expect("one, first", r.current(), 0);
    for (int i = 0; i < 5; i++) { expect("one, retry", r.retry(), 0); }

    // Four networks: in order, then round again.
    r.begin(0b1111);
    expect("four, first", r.current(), 0);
    const int order[] = {1, 2, 3, 0, 1};
    for (int want : order) { expect("four, retry", r.retry(), want); }

    // Empty places are skipped, the first one included.
    r.begin(0b1010);
    expect("gaps, first", r.current(), 1);
    expect("gaps, retry", r.retry(), 3);
    expect("gaps, wraps", r.retry(), 1);

    // A lost network gets one more try, then the others follow.
    r.begin(0b0111);
    expect("lost, reach 2", r.retry(), 1);
    r.joined();
    r.joined();
    expect("lost, same again", r.retry(), 1);
    expect("lost, next", r.retry(), 2);
    expect("lost, wraps", r.retry(), 0);

    // begin() starts over.
    r.joined();
    r.begin(0b0011);
    expect("begin again, first", r.current(), 0);
    expect("begin again, retry", r.retry(), 1);

    // Nothing saved: stays at network 1 and does not hang.
    r.begin(0);
    expect("none, first", r.current(), 0);
    expect("none, retry", r.retry(), 0);

    if (failures == 0) { std::printf("test_wifi_networks: all passed\n"); }
    return failures == 0 ? 0 : 1;
}
