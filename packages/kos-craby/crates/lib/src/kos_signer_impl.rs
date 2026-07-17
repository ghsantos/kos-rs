use craby::prelude::*;
use anyhow::{anyhow, bail};

use crate::convert::*;
use crate::generated::*;

use kos::crypto::mnemonic::mnemonic_to_seed;
use lwk_signer::bip39::{Language, Mnemonic};
use lwk_wollet::bitcoin::bip32::Xpriv;
use lwk_wollet::bitcoin::Network;
use lwk_wollet::elements_miniscript::ToPublicKey;
use lwk_wollet::elements_miniscript::{
    bitcoin::bip32::{ChildNumber, DerivationPath},
    bitcoin::hashes::{hmac, sha512},
    elements::{bitcoin::bip32::Xpub, secp256k1_zkp::Secp256k1},
    slip77::MasterBlindingKey,
};
use lwk_wollet::hashes::{sha256, Hash, HashEngine, Hmac, HmacEngine};
use lwk_wollet::secp256k1;
use lwk_wollet::secp256k1::Message;

pub struct KosSigner {
    ctx: Context,
}

fn derive_from_mnemonic(
    mnemonic: &str,
    passphrase: &str,
    is_mainnet: bool,
    index: Number,
) -> anyhow::Result<Vec<u8>> {
    let index = number_to_u32(index, "index")?;
    if index >= 0x80000000 {
        bail!("index too large");
    }

    let seed = mnemonic_to_seed(mnemonic, passphrase).map_err(|e| anyhow!(e.to_string()))?;
    let network = if is_mainnet {
        Network::Bitcoin
    } else {
        Network::Testnet
    };
    let root = Xpriv::new_master(network, &seed).map_err(|e| anyhow!("xpriv failed: {}", e))?;
    let secp = Secp256k1::new();

    const BIP85_BIP39_INDEX: ChildNumber = ChildNumber::Hardened { index: 39 };
    let language_index = 0;
    let word_count = mnemonic.split_whitespace().count() as u32;
    let lang = Language::English;

    let path = DerivationPath::from(vec![
        BIP85_BIP39_INDEX,
        ChildNumber::Hardened {
            index: language_index,
        },
        ChildNumber::from_hardened_idx(word_count).map_err(|_| anyhow!("invalid word count"))?,
        ChildNumber::from_hardened_idx(index).map_err(|_| anyhow!("invalid index"))?,
    ]);

    let data = derive(&secp, &root, &path)?;
    let len = word_count * 4 / 3;
    let derived_mnemonic =
        Mnemonic::from_entropy_in(lang, &data[0..len as usize])
            .map_err(|_| anyhow!("mnemonic from entropy failed"))?;
    let mnemonic_str = derived_mnemonic.to_string();
    Ok(mnemonic_str.as_bytes().to_vec())
}

fn derive<C: secp256k1::Signing, P: AsRef<[ChildNumber]>>(
    secp: &Secp256k1<C>,
    root: &Xpriv,
    path: &P,
) -> anyhow::Result<Vec<u8>> {
    let bip85_root = root
        .derive_priv(secp, path)
        .map_err(|_| anyhow!("derive failed"))?;
    let derived = bip85_root
        .derive_priv(secp, path)
        .map_err(|_| anyhow!("derive failed"))?;
    let mut h = hmac::HmacEngine::<sha512::Hash>::new("bip-entropy-from-k".as_bytes());
    h.input(&derived.private_key.secret_bytes());
    let data = hmac::Hmac::from_engine(h).to_byte_array();
    Ok(data.to_vec())
}

#[craby_module]
impl KosSignerSpec for KosSigner {
    fn generate_xpub(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let xprv = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let secp = Secp256k1::new();
        promise::resolve(Xpub::from_priv(&secp, &xprv).encode().to_vec())
    }

    fn get_xpub_as_string(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
    ) -> Promise<String> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let xprv = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let secp = Secp256k1::new();
        promise::resolve(Xpub::from_priv(&secp, &xprv).public_key.to_string())
    }

    fn derive_xpub(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
        derivation_path: &str,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let xprv = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let der: DerivationPath = derivation_path
            .parse()
            .map_err(|_| anyhow!("invalid derivation path"))?;
        let secp = Secp256k1::new();
        let derived = xprv
            .derive_priv(&secp, &der)
            .map_err(|_| anyhow!("derive failed"))?;
        promise::resolve(Xpub::from_priv(&secp, &derived).encode().to_vec())
    }

    fn slip_77_master_blinding_key(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        promise::resolve(MasterBlindingKey::from_seed(&seed).as_bytes().to_vec())
    }

    fn sign_ecdsa_recoverable(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
        msg: ArrayBuffer,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let secp = Secp256k1::new();
        let keypair = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?
            .to_keypair(&secp);
        let s = msg.as_slice();
        let message = Message::from_digest_slice(s)
            .map_err(|_| anyhow!("invalid message digest"))?;
        let recoverable_sig = secp.sign_ecdsa_recoverable(&message, &keypair.secret_key());
        let (recovery_id, sig) = recoverable_sig.serialize_compact();
        let mut complete_signature = vec![31 + recovery_id.to_i32() as u8];
        complete_signature.extend_from_slice(&sig);
        promise::resolve(complete_signature)
    }

    fn hmac_sha_256(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
        derivation_path: &str,
        msg: ArrayBuffer,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let xprv = Xpriv::new_master(Network::Bitcoin, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let der: DerivationPath = derivation_path
            .parse()
            .map_err(|_| anyhow!("invalid derivation path"))?;
        let secp = Secp256k1::new();
        let priv_key = xprv
            .derive_priv(&secp, &der)
            .map_err(|_| anyhow!("derive failed"))?;
        let mut engine =
            HmacEngine::<sha256::Hash>::new(priv_key.to_priv().to_bytes().as_slice());
        engine.input(msg.as_slice());
        promise::resolve(Hmac::<sha256::Hash>::from_engine(engine).as_byte_array().to_vec())
    }

    fn ecies_encrypt(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
        msg: ArrayBuffer,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let xprv = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let secp = Secp256k1::new();
        let keypair = xprv.to_keypair(&secp);
        let rc_pub = keypair.public_key().to_public_key().to_bytes();
        promise::resolve(
            ecies::encrypt(&rc_pub, &msg)
                .map_err(|e| anyhow!("could not encrypt data: {}", e))?,
        )
    }

    fn ecies_decrypt(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
        msg: ArrayBuffer,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let xprv = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let rc_prv = xprv.to_priv().to_bytes();
        promise::resolve(
            ecies::decrypt(&rc_prv, &msg)
                .map_err(|e| anyhow!("could not decrypt data: {}", e))?,
        )
    }

    fn sign_ecdsa(
        &mut self,
        mnemonic: &str,
        passphrase: &str,
        is_mainnet: Boolean,
        index: Number,
        derivation_path: &str,
        msg: ArrayBuffer,
    ) -> Promise<ArrayBuffer> {
        let seed = derive_from_mnemonic(mnemonic, passphrase, is_mainnet, index)?;
        let network = if is_mainnet {
            Network::Bitcoin
        } else {
            Network::Testnet
        };
        let xprv = Xpriv::new_master(network, &seed)
            .map_err(|e| anyhow!("xpriv failed: {}", e))?;
        let secp = Secp256k1::new();
        let der: DerivationPath = derivation_path
            .parse()
            .map_err(|_| anyhow!("invalid derivation path"))?;
        let ext_derived = xprv
            .derive_priv(&secp, &der)
            .map_err(|_| anyhow!("derive failed"))?;
        let sig = secp.sign_ecdsa_low_r(
            &Message::from_digest(
                msg.try_into()
                    .map_err(|_| anyhow!("invalid message digest"))?,
            ),
            &ext_derived.private_key,
        );
        promise::resolve(sig.serialize_der().to_vec())
    }
}
