/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_day5_demo
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <errno.h>
#include "demo.h"

struct demo_config { uint32_t initial_value; };
struct demo_data {
    struct k_spinlock lock;
    uint32_t value;
};

static int demo_read_impl(const struct device *dev, uint32_t *value)
{
    if (value == NULL) { return -EINVAL; }
    struct demo_data *data = dev->data;
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    *value = data->value;
    k_spin_unlock(&data->lock, key);
    return 0;
}
static int demo_write_impl(const struct device *dev, uint32_t value)
{
    struct demo_data *data = dev->data;
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    data->value = value;
    k_spin_unlock(&data->lock, key);
    return 0;
}
static int demo_init(const struct device *dev)
{
    const struct demo_config *config = dev->config;
    struct demo_data *data = dev->data;
    data->value = config->initial_value;
    return 0;
}
static const struct demo_api demo_api = {
    .read = demo_read_impl,
    .write = demo_write_impl,
};
#define DEMO_DEFINE(inst)                                                   \
    static struct demo_data demo_data_##inst;                              \
    static const struct demo_config demo_config_##inst = {                 \
        .initial_value = DT_INST_PROP(inst, initial_value),                \
    };                                                                    \
    DEVICE_DT_INST_DEFINE(inst, demo_init, NULL, &demo_data_##inst,          \
                          &demo_config_##inst, POST_KERNEL, 80, &demo_api);
DT_INST_FOREACH_STATUS_OKAY(DEMO_DEFINE)
