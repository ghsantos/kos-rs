use craby::prelude::*;
use anyhow::anyhow;

use crate::convert::*;
use crate::ffi::bridging::*;
use crate::generated::*;

use kos::chains::{get_chain_by_base_id, get_chain_by_params, CustomChainType, Transaction};
use kos::crypto::cipher::{self, CipherAlgo};
use kos::crypto::mnemonic;
use kos_codec::{encode_for_broadcast, encode_for_sign_message, encode_for_signing, KosCodedAccount};

macro_rules! try_kos {
    ($e:expr) => {
        $e.map_err(|e| anyhow!(e.to_string()))?
    };
}

pub struct KosCraby {
    ctx: Context,
}

#[craby_module]
impl KosCrabySpec for KosCraby {
    fn generate_mnemonic(&mut self, size: Number) -> Promise<String> {
        let size = number_to_usize(size, "size")?;
        let mnemonic = try_kos!(mnemonic::generate_mnemonic(size));
        promise::resolve(mnemonic.to_phrase())
    }

    fn validate_mnemonic(&mut self, mnemonic: &str) -> Boolean {
        mnemonic::validate_mnemonic(mnemonic).is_ok()
    }

    fn get_path_by_chain(
        &mut self,
        chain_id: Number,
        index: Number,
        use_legacy_path: Boolean,
    ) -> Promise<String> {
        let chain_id = number_to_u32(chain_id, "chainId")?;
        let index = number_to_u32(index, "index")?;
        let chain = get_chain_by_base_id(chain_id)
            .ok_or_else(|| anyhow!("unsupported chain"))?;
        promise::resolve(chain.get_path(index, use_legacy_path))
    }

    fn generate_wallet_from_mnemonic(
        &mut self,
        mnemonic: &str,
        chain_id: Number,
        index: Number,
        options: Nullable<WalletOptions>,
    ) -> Promise<KOSAccount> {
        let chain_id_f64 = chain_id;
        let chain_id = number_to_u32(chain_id_f64, "chainId")?;
        let index = number_to_u32(index, "index")?;

        let chain_params = wallet_options_from_nullable(chain_id, &options);
        let chain = get_chain_by_params(chain_params)
            .ok_or_else(|| anyhow!("unsupported chain"))?;

        if !mnemonic::validate_mnemonic(mnemonic).is_ok() {
            return promise::reject("invalid mnemonic");
        }

        let use_legacy_path = options.value_of().map(|o| o.use_legacy_path).unwrap_or(false);
        let seed = try_kos!(chain.mnemonic_to_seed(mnemonic.to_string(), String::from("")));
        let path = chain.get_path(index, use_legacy_path);
        let private_key = try_kos!(chain.derive(seed, path.clone()));
        let public_key = try_kos!(chain.get_pbk(private_key.clone()));
        let address = try_kos!(chain.get_address(public_key.clone()));

        promise::resolve(KOSAccount {
            chain_id: chain_id_f64,
            private_key: hex::encode(private_key),
            public_key: hex::encode(public_key),
            address,
            path,
            options: options.into(),
        })
    }

    fn generate_wallet_from_private_key(
        &mut self,
        chain_id: Number,
        private_key: &str,
        options: Nullable<WalletOptions>,
    ) -> Promise<KOSAccount> {
        let chain_id_f64 = chain_id;
        let chain_id = number_to_u32(chain_id_f64, "chainId")?;

        let chain_params = wallet_options_from_nullable(chain_id, &options);
        let chain = get_chain_by_params(chain_params)
            .ok_or_else(|| anyhow!("unsupported chain"))?;

        let public_key = try_kos!(chain.get_pbk(hex::decode(private_key)?));
        let address = try_kos!(chain.get_address(public_key.clone()));

        promise::resolve(KOSAccount {
            chain_id: chain_id_f64,
            private_key: private_key.to_string(),
            public_key: hex::encode(public_key),
            address,
            path: String::new(),
            options: options.into(),
        })
    }

    fn sign_transaction(
        &mut self,
        account: KOSAccount,
        raw: &str,
        options: Nullable<TransactionOptions>,
    ) -> Promise<KOSTransaction> {
        let KOSAccount {
            chain_id: chain_id_f64,
            private_key,
            public_key,
            address,
            path: _,
            options: account_options,
        } = account;

        let chain_id = number_to_u32(chain_id_f64, "account.chainId")?;
        let chain_params = if account_options.null {
            CustomChainType::NotCustomBase(chain_id)
        } else {
            wallet_options_to_chain_type(chain_id, &account_options.val)
        };
        let chain = get_chain_by_params(chain_params)
            .ok_or_else(|| anyhow!("unsupported chain"))?;

        let tx_options = transaction_options_from_nullable(&options)?;
        let transaction = Transaction {
            raw_data: hex::decode(raw)?,
            signature: Vec::new(),
            tx_hash: Vec::new(),
            options: tx_options,
        };

        let kos_codec_acc = KosCodedAccount {
            chain_id,
            address: address.clone(),
            public_key: public_key.clone(),
        };

        let encoded = try_kos!(encode_for_signing(kos_codec_acc.clone(), transaction));
        let signed = try_kos!(chain.sign_tx(hex::decode(private_key)?, encoded));
        let encoded_to_broadcast = try_kos!(encode_for_broadcast(kos_codec_acc, signed));

        promise::resolve(KOSTransaction {
            chain_id: chain_id_f64,
            raw: hex::encode(encoded_to_broadcast.raw_data),
            sender: address,
            signature: hex::encode(encoded_to_broadcast.signature),
        })
    }

    fn sign_message(
        &mut self,
        account: KOSAccount,
        message_hex: &str,
        legacy: Boolean,
    ) -> Promise<String> {
        let KOSAccount {
            chain_id: chain_id_f64,
            private_key,
            public_key,
            address,
            path: _,
            options: account_options,
        } = account;

        let chain_id = number_to_u32(chain_id_f64, "account.chainId")?;
        let chain_params = if account_options.null {
            CustomChainType::NotCustomBase(chain_id)
        } else {
            wallet_options_to_chain_type(chain_id, &account_options.val)
        };
        let chain = get_chain_by_params(chain_params)
            .ok_or_else(|| anyhow!("unsupported chain"))?;

        let message = hex::decode(message_hex)?;
        let kos_codec_acc = KosCodedAccount {
            chain_id,
            address,
            public_key,
        };
        let message_encoded = try_kos!(encode_for_sign_message(kos_codec_acc, message));
        let signature = try_kos!(chain.sign_message(hex::decode(private_key)?, message_encoded, legacy));

        promise::resolve(hex::encode(signature))
    }

    fn encrypt_with_gcm(
        &mut self,
        data: &str,
        password: &str,
        iterations: Number,
    ) -> Promise<String> {
        let iterations = number_to_u32(iterations, "iterations")?;
        let encrypted = try_kos!(CipherAlgo::GCM.encrypt(data.as_bytes(), password, iterations));
        promise::resolve(hex::encode(encrypted))
    }

    fn encrypt_with_cbc(
        &mut self,
        data: &str,
        password: &str,
        iterations: Number,
    ) -> Promise<String> {
        let iterations = number_to_u32(iterations, "iterations")?;
        let encrypted = try_kos!(CipherAlgo::CBC.encrypt(data.as_bytes(), password, iterations));
        promise::resolve(hex::encode(encrypted))
    }

    fn encrypt_with_cfb(
        &mut self,
        data: &str,
        password: &str,
        iterations: Number,
    ) -> Promise<String> {
        let iterations = number_to_u32(iterations, "iterations")?;
        let encrypted = try_kos!(CipherAlgo::CFB.encrypt(data.as_bytes(), password, iterations));
        promise::resolve(hex::encode(encrypted))
    }

    fn decrypt(&mut self, data: &str, password: &str, iterations: Number) -> Promise<String> {
        let iterations = number_to_u32(iterations, "iterations")?;
        let data_in_byte = hex::decode(data)?;
        let decrypted = try_kos!(cipher::decrypt(&data_in_byte, password, iterations));
        promise::resolve(String::from_utf8_lossy(&decrypted).to_string())
    }

    fn is_chain_supported(&mut self, chain_id: Number) -> Boolean {
        match number_to_u32(chain_id, "chainId") {
            Ok(id) => kos::chains::is_chain_supported(id),
            Err(_) => false,
        }
    }

    fn get_supported_chains(&mut self) -> Array<Number> {
        kos::chains::get_supported_chains()
            .into_iter()
            .map(|id| id as f64)
            .collect()
    }
}
