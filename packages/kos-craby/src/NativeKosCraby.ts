import type { NativeModule } from 'craby-modules';
import { NativeModuleRegistry } from 'craby-modules';

export interface WalletOptions {
  useLegacyPath: boolean;
  ethChainId: number | null;
  icpKeyType: string | null;
}

export interface KOSAccount {
  chainId: number;
  privateKey: string;
  publicKey: string;
  address: string;
  path: string;
  options: WalletOptions | null;
}

export interface KOSTransaction {
  chainId: number;
  raw: string;
  sender: string;
  signature: string;
}

export interface EvmTransactionOptions {
  chainId: number;
}

export interface BtcTransactionOptions {
  inputAmounts: string[]; // u64 values as decimal strings
  prevScripts: string[];  // base64-encoded bytes
}

export interface SubstrateTransactionOptions {
  call: ArrayBuffer;
  era: ArrayBuffer;
  nonce: number;
  tip: string;            // u64 as decimal string
  assetId: string | null;
  blockHash: ArrayBuffer;
  genesisHash: ArrayBuffer;
  specVersion: number;
  transactionVersion: number;
  appId: number | null;
  signedExtensions: string[] | null;
}

export interface CosmosTransactionOptions {
  chainId: string;
  accountNumber: string;  // u64 as decimal string
}

export interface TransactionOptions {
  evm: EvmTransactionOptions | null;
  btc: BtcTransactionOptions | null;
  substrate: SubstrateTransactionOptions | null;
  cosmos: CosmosTransactionOptions | null;
}

export interface Spec extends NativeModule {
  generateMnemonic(size: number): Promise<string>;
  validateMnemonic(mnemonic: string): boolean;
  getPathByChain(chainId: number, index: number, useLegacyPath: boolean): Promise<string>;

  generateWalletFromMnemonic(
    mnemonic: string,
    chainId: number,
    index: number,
    options: WalletOptions | null
  ): Promise<KOSAccount>;

  generateWalletFromPrivateKey(
    chainId: number,
    privateKey: string,
    options: WalletOptions | null
  ): Promise<KOSAccount>;

  signTransaction(
    account: KOSAccount,
    raw: string,
    options: TransactionOptions | null
  ): Promise<KOSTransaction>;

  signMessage(account: KOSAccount, messageHex: string, legacy: boolean): Promise<string>;

  encryptWithGcm(data: string, password: string, iterations: number): Promise<string>;
  encryptWithCbc(data: string, password: string, iterations: number): Promise<string>;
  encryptWithCfb(data: string, password: string, iterations: number): Promise<string>;
  decrypt(data: string, password: string, iterations: number): Promise<string>;

  isChainSupported(chainId: number): boolean;
  getSupportedChains(): number[];
}

export default NativeModuleRegistry.getEnforcing<Spec>('KosCraby');
