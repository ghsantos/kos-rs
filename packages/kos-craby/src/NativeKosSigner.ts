import type { NativeModule } from 'craby-modules';
import { NativeModuleRegistry } from 'craby-modules';

export interface Spec extends NativeModule {
  generateXpub(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number
  ): Promise<ArrayBuffer>;

  getXpubAsString(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number
  ): Promise<string>;

  deriveXpub(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number,
    derivationPath: string
  ): Promise<ArrayBuffer>;

  slip77MasterBlindingKey(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number
  ): Promise<ArrayBuffer>;

  signEcdsaRecoverable(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number,
    msg: ArrayBuffer
  ): Promise<ArrayBuffer>;

  signEcdsa(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number,
    derivationPath: string,
    msg: ArrayBuffer
  ): Promise<ArrayBuffer>;

  hmacSha256(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number,
    derivationPath: string,
    msg: ArrayBuffer
  ): Promise<ArrayBuffer>;

  eciesEncrypt(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number,
    msg: ArrayBuffer
  ): Promise<ArrayBuffer>;

  eciesDecrypt(
    mnemonic: string,
    passphrase: string,
    isMainnet: boolean,
    index: number,
    msg: ArrayBuffer
  ): Promise<ArrayBuffer>;
}

export default NativeModuleRegistry.getEnforcing<Spec>('KosSigner');
