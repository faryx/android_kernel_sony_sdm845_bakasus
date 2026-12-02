// SPDX-License-Identifier: GPL-2.0-only
/*
 * Cryptographic API: LZ4KDR compressor/decompressor wrapper (4.9 crypto_comp API)
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/crypto.h>
#include <linux/vmalloc.h>
#include <linux/lz4kdr.h>

struct lz4kdr_ctx {
	void *ht;
};

static int lz4kdr_init(struct crypto_tfm *tfm)
{
	struct lz4kdr_ctx *ctx = crypto_tfm_ctx(tfm);

	ctx->ht = vmalloc(lz4kdr_encode_state_bytes_min());
	if (!ctx->ht)
		return -ENOMEM;

	return 0;
}

static void lz4kdr_exit(struct crypto_tfm *tfm)
{
	struct lz4kdr_ctx *ctx = crypto_tfm_ctx(tfm);

	vfree(ctx->ht);
}

static int lz4kdr_compress(struct crypto_tfm *tfm, const u8 *src,
			   unsigned int slen, u8 *dst, unsigned int *dlen)
{
	struct lz4kdr_ctx *ctx = crypto_tfm_ctx(tfm);
	int err;

	err = LZ4KDR_compress_default(src, dst, slen, *dlen, ctx->ht);
	if (err < 0)
		return -EINVAL;

	*dlen = err;
	return 0;
}

static int lz4kdr_decompress(struct crypto_tfm *tfm, const u8 *src,
			     unsigned int slen, u8 *dst, unsigned int *dlen)
{
	int err;

	err = LZ4KDR_decompress_safe(src, dst, slen, *dlen);
	if (err < 0)
		return -EINVAL;

	*dlen = err;
	return 0;
}

static struct crypto_alg alg_lz4kdr = {
	.cra_name		= "lz4kdr",
	.cra_flags		= CRYPTO_ALG_TYPE_COMPRESS,
	.cra_ctxsize		= sizeof(struct lz4kdr_ctx),
	.cra_module		= THIS_MODULE,
	.cra_list		= LIST_HEAD_INIT(alg_lz4kdr.cra_list),
	.cra_init		= lz4kdr_init,
	.cra_exit		= lz4kdr_exit,
	.cra_u			= { .compress = {
	.coa_compress		= lz4kdr_compress,
	.coa_decompress		= lz4kdr_decompress } }
};

static int __init lz4kdr_mod_init(void)
{
	return crypto_register_alg(&alg_lz4kdr);
}

static void __exit lz4kdr_mod_fini(void)
{
	crypto_unregister_alg(&alg_lz4kdr);
}

module_init(lz4kdr_mod_init);
module_exit(lz4kdr_mod_fini);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("LZ4KDR Compression Algorithm");
MODULE_ALIAS_CRYPTO("lz4kdr");
