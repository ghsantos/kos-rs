use anyhow::{anyhow, bail};
use bigdecimal::BigDecimal;
use kos::chains::{ChainOptions, CustomChainType};
use kos::crypto::base64::simple_base64_decode;
use num_bigint::{BigInt, Sign as NumSign};

use crate::ffi::bridging as b;
use craby::prelude::Nullable;

pub fn number_to_u32(n: f64, name: &str) -> anyhow::Result<u32> {
    if n < 0.0 || n.fract() != 0.0 || n > u32::MAX as f64 {
        bail!("{} must be a non-negative integer in u32 range", name);
    }
    Ok(n as u32)
}

pub fn number_to_usize(n: f64, name: &str) -> anyhow::Result<usize> {
    if n < 0.0 || n.fract() != 0.0 {
        bail!("{} must be a non-negative integer", name);
    }
    Ok(n as usize)
}

pub fn wallet_options_to_chain_type(
    chain_id: u32,
    options: &b::WalletOptions,
) -> CustomChainType {
    if !options.eth_chain_id.null {
        return CustomChainType::CustomEth(number_to_u32(options.eth_chain_id.val, "ethChainId").unwrap_or(chain_id));
    }
    if !options.icp_key_type.null {
        return CustomChainType::CustomIcp(options.icp_key_type.val.clone());
    }
    CustomChainType::NotCustomBase(chain_id)
}

pub fn wallet_options_from_nullable(
    chain_id: u32,
    options: &Nullable<b::WalletOptions>,
) -> CustomChainType {
    match options.value_of() {
        Some(opts) => wallet_options_to_chain_type(chain_id, opts),
        None => CustomChainType::NotCustomBase(chain_id),
    }
}

pub fn transaction_options_from_nullable(
    options: &Nullable<b::TransactionOptions>,
) -> anyhow::Result<Option<ChainOptions>> {
    match options.value_of() {
        Some(opts) => convert_tx_options(opts),
        None => Ok(None),
    }
}

pub fn convert_tx_options(options: &b::TransactionOptions) -> anyhow::Result<Option<ChainOptions>> {
    if !options.evm.null {
        let evm = &options.evm.val;
        return Ok(Some(ChainOptions::EVM {
            chain_id: number_to_u32(evm.chain_id, "evm.chainId")?,
        }));
    }

    if !options.btc.null {
        let btc = &options.btc.val;
        let mut prev_scripts = Vec::with_capacity(btc.prev_scripts.len());
        for s in &btc.prev_scripts {
            prev_scripts.push(simple_base64_decode(s).unwrap_or_default());
        }
        let mut input_amounts = Vec::with_capacity(btc.input_amounts.len());
        for a in &btc.input_amounts {
            input_amounts.push(a.parse::<u64>().map_err(|_| anyhow!("invalid BTC input amount"))?);
        }
        return Ok(Some(ChainOptions::BTC {
            prev_scripts,
            input_amounts,
        }));
    }

    if !options.substrate.null {
        let sub = &options.substrate.val;
        let asset_id = if sub.asset_id.null {
            None
        } else {
            Some(sub.asset_id.val.clone())
        };
        let app_id = if sub.app_id.null {
            None
        } else {
            Some(number_to_u32(sub.app_id.val, "substrate.appId")?)
        };
        let signed_extensions = if sub.signed_extensions.null {
            None
        } else {
            Some(sub.signed_extensions.val.clone())
        };

        return Ok(Some(ChainOptions::SUBSTRATE {
            call: sub.call.clone(),
            era: sub.era.clone(),
            nonce: number_to_u32(sub.nonce, "substrate.nonce")?,
            tip: sub.tip.parse::<u64>().map_err(|_| anyhow!("invalid substrate tip"))?,
            asset_id,
            block_hash: sub.block_hash.clone(),
            genesis_hash: sub.genesis_hash.clone(),
            spec_version: number_to_u32(sub.spec_version, "substrate.specVersion")?,
            transaction_version: number_to_u32(sub.transaction_version, "substrate.transactionVersion")?,
            app_id,
            signed_extensions,
        }));
    }

    if !options.cosmos.null {
        let cosmos = &options.cosmos.val;
        return Ok(Some(ChainOptions::COSMOS {
            chain_id: cosmos.chain_id.clone(),
            account_number: cosmos
                .account_number
                .parse::<u64>()
                .map_err(|_| anyhow!("invalid cosmos account number"))?,
        }));
    }

    Ok(None)
}

fn sign_from_bignum(sign: NumSign) -> b::Sign {
    match sign {
        NumSign::Minus => b::Sign::Minus,
        NumSign::NoSign => b::Sign::NoSign,
        NumSign::Plus => b::Sign::Plus,
    }
}

fn sign_to_bignum(sign: &b::Sign) -> NumSign {
    match sign {
        &b::Sign::Minus => NumSign::Minus,
        &b::Sign::NoSign => NumSign::NoSign,
        &b::Sign::Plus => NumSign::Plus,
        _ => NumSign::NoSign,
    }
}

pub fn big_number_to_bigdecimal(value: &b::BigNumber) -> anyhow::Result<BigDecimal> {
    let digits: Vec<u32> = value
        .digits
        .iter()
        .map(|&d| {
            if d < 0.0 || d.fract() != 0.0 || d > u32::MAX as f64 {
                0
            } else {
                d as u32
            }
        })
        .collect();
    let scale = value
        .scale
        .parse::<i64>()
        .map_err(|_| anyhow!("invalid big number scale"))?;
    let sign = sign_to_bignum(&value.sign);
    Ok(BigDecimal::new(BigInt::new(sign, digits), scale))
}

pub fn bigdecimal_to_big_number(value: BigDecimal) -> b::BigNumber {
    let (bigint, scale) = value.into_bigint_and_scale();
    let sign = sign_from_bignum(bigint.sign());
    let digits = bigint.to_u32_digits().1;
    b::BigNumber {
        digits: digits.into_iter().map(|d| d as f64).collect(),
        scale: scale.to_string(),
        sign,
    }
}
