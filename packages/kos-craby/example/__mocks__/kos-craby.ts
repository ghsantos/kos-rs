export const KosCraby = {
  generateMnemonic: jest.fn(() => Promise.resolve('')),
  validateMnemonic: jest.fn(() => true),
  getPathByChain: jest.fn(() => Promise.resolve('')),
  generateWalletFromMnemonic: jest.fn(() =>
    Promise.resolve({
      chainId: 1,
      privateKey: '',
      publicKey: '',
      address: '',
      path: '',
      options: null,
    }),
  ),
  generateWalletFromPrivateKey: jest.fn(() =>
    Promise.resolve({
      chainId: 1,
      privateKey: '',
      publicKey: '',
      address: '',
      path: '',
      options: null,
    }),
  ),
  signTransaction: jest.fn(() =>
    Promise.resolve({chainId: 1, raw: '', sender: '', signature: ''}),
  ),
  signMessage: jest.fn(() => Promise.resolve('')),
  encryptWithGcm: jest.fn(() => Promise.resolve('')),
  encryptWithCbc: jest.fn(() => Promise.resolve('')),
  encryptWithCfb: jest.fn(() => Promise.resolve('')),
  decrypt: jest.fn(() => Promise.resolve('')),
  isChainSupported: jest.fn(() => true),
  getSupportedChains: jest.fn(() => Promise.resolve([1])),
};

export const KosNumbers = {
  bigNumberNew: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberNewZero: jest.fn(() => ({digits: [0], scale: '0', sign: 'noSign'})),
  bigNumberString: jest.fn(() => '0'),
  bigNumberAdd: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberSubtract: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberMultiply: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberDivide: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberPow: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberIsEqual: jest.fn(() => true),
  bigNumberIsGt: jest.fn(() => false),
  bigNumberIsGte: jest.fn(() => true),
  bigNumberIsLt: jest.fn(() => false),
  bigNumberIsLte: jest.fn(() => true),
  bigNumberAbsolute: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberIsZero: jest.fn(() => false),
  bigNumberIncrement: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberDecrement: jest.fn(() =>
    Promise.resolve({digits: [], scale: '0', sign: 'plus'}),
  ),
  bigNumberIsPositive: jest.fn(() => true),
  bigNumberIsNegative: jest.fn(() => false),
};

export const KosSigner = {
  generateXpub: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  getXpubAsString: jest.fn(() => Promise.resolve('')),
  deriveXpub: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  slip77MasterBlindingKey: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  signEcdsaRecoverable: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  signEcdsa: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  hmacSha256: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  eciesEncrypt: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
  eciesDecrypt: jest.fn(() => Promise.resolve(new ArrayBuffer(0))),
};
