/* SPDX-License-Identifier: GPL-2.0 OR Linux-OpenIB */
/*
 * Copyright (c) 2024, NVIDIA CORPORATION & AFFILIATES. All rights reserved
 */

#ifndef _MLX5_DATA_DIRECT_H
#define _MLX5_DATA_DIRECT_H

#include <linux/list.h>
#include <linux/mutex.h>
#include <linux/mlx5/device.h>

struct mlx5_core_dev;

struct mlx5_data_direct_dev {
	struct device *device;
	struct pci_dev *pdev;
	char *vuid;
	struct list_head list;
};

struct mlx5_data_direct {
	struct mlx5_data_direct_dev *dev;
	/* protects @dev, the unbind callback and serializes against bind/unbind */
	struct mutex lock;
	u32 pdn;
	u32 mkey;
	u32 mkey_ro;
	u8  mkey_ro_valid : 1;
	char vuid[MLX5_ST_SZ_BYTES(array1024_auto) + 1];
	struct list_head reg_list;
	void (*unbind)(void *priv);
	void *priv;
};

int mlx5_data_direct_init(struct mlx5_core_dev *mdev);
void mlx5_data_direct_cleanup(struct mlx5_core_dev *mdev);

int mlx5_data_direct_register(struct mlx5_core_dev *mdev,
			      void (*unbind)(void *priv), void *priv);
void mlx5_data_direct_unregister(struct mlx5_core_dev *mdev);

#endif /* _MLX5_DATA_DIRECT_H */
