/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_DEMO_H_
#define TECHDHABA_DEMO_H_
#include <zephyr/device.h>
#include <stdint.h>
/* Private supervisor-only API. This is not a generated userspace subsystem. */
struct demo_api {
    int (*read)(const struct device *dev, uint32_t *value);
    int (*write)(const struct device *dev, uint32_t value);
};
static inline int demo_read(const struct device *dev, uint32_t *value)
{
    const struct demo_api *api = (const struct demo_api *)dev->api;
    return api->read(dev, value);
}
static inline int demo_write(const struct device *dev, uint32_t value)
{
    const struct demo_api *api = (const struct demo_api *)dev->api;
    return api->write(dev, value);
}
#endif
