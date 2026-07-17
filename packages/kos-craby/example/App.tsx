import React, {useCallback, useState} from 'react';
import {
  Button,
  SafeAreaView,
  ScrollView,
  StyleSheet,
  Text,
  View,
} from 'react-native';

import {KosCraby, KosNumbers, KosSigner, type BigNumber} from 'kos-craby';

const TEST_MNEMONIC =
  'abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about';

export default function App() {
  const [logs, setLogs] = useState<string[]>([]);

  const log = useCallback((message: string) => {
    setLogs(prev => [message, ...prev]);
  }, []);

  const runTest = useCallback(
    async (label: string, fn: () => Promise<unknown>) => {
      try {
        const result = await fn();
        log(`[OK] ${label}: ${formatResult(result)}`);
      } catch (error) {
        log(`[ERR] ${label}: ${String(error)}`);
      }
    },
    [log],
  );

  const runKosCrabyTests = useCallback(async () => {
    await runTest('generateMnemonic', async () =>
      KosCraby.generateMnemonic(12),
    );
    await runTest('validateMnemonic', async () =>
      KosCraby.validateMnemonic(TEST_MNEMONIC),
    );
    const supported = await KosCraby.getSupportedChains();
    log(`[INFO] supported chains: ${supported.join(', ')}`);
    const chainId = supported.find(() => true) ?? 1;
    await runTest('isChainSupported(1)', async () =>
      KosCraby.isChainSupported(1),
    );
    await runTest('getPathByChain', async () =>
      KosCraby.getPathByChain(chainId, 0, false),
    );
    await runTest('generateWalletFromMnemonic', async () => {
      const account = await KosCraby.generateWalletFromMnemonic(
        TEST_MNEMONIC,
        chainId,
        0,
        null,
      );
      return `address=${account.address}`;
    });
    await runTest('signMessage', async () => {
      const account = await KosCraby.generateWalletFromMnemonic(
        TEST_MNEMONIC,
        chainId,
        0,
        null,
      );
      return KosCraby.signMessage(account, '68656c6c6f', false);
    });
  }, [runTest, log]);

  const runKosNumbersTests = useCallback(async () => {
    let a: BigNumber;
    let b: BigNumber;
    await runTest('bigNumberNew', async () => {
      a = await KosNumbers.bigNumberNew('123.456');
      return `digits=${a.digits.length}, scale=${a.scale}`;
    });
    await runTest('bigNumberNewZero', () =>
      Promise.resolve(KosNumbers.bigNumberNewZero()),
    );
    await runTest('bigNumberAdd', async () => {
      a = await KosNumbers.bigNumberNew('123.456');
      b = await KosNumbers.bigNumberNew('10.544');
      const sum = await KosNumbers.bigNumberAdd(a, b);
      return KosNumbers.bigNumberString(sum);
    });
    await runTest('bigNumberMultiply', async () => {
      a = await KosNumbers.bigNumberNew('2.5');
      b = await KosNumbers.bigNumberNew('4');
      const product = await KosNumbers.bigNumberMultiply(a, b);
      return KosNumbers.bigNumberString(product);
    });
    await runTest('bigNumberIsEqual', async () => {
      a = await KosNumbers.bigNumberNew('10');
      b = await KosNumbers.bigNumberNew('10.00');
      return KosNumbers.bigNumberIsEqual(a, b);
    });
  }, [runTest]);

  const runKosSignerTests = useCallback(async () => {
    await runTest('generateXpub', async () => {
      const xpub = await KosSigner.generateXpub(TEST_MNEMONIC, '', true, 0);
      return `length=${xpub.byteLength}`;
    });
    await runTest('getXpubAsString', async () =>
      KosSigner.getXpubAsString(TEST_MNEMONIC, '', true, 0),
    );
    await runTest('deriveXpub', async () =>
      KosSigner.deriveXpub(
        TEST_MNEMONIC,
        '',
        true,
        0,
        "m/84'/0'/0'",
      ),
    );
    await runTest('hmacSha256', async () => {
      const msg = new Uint8Array([1, 2, 3]).buffer;
      const mac = await KosSigner.hmacSha256(
        TEST_MNEMONIC,
        '',
        true,
        0,
        "m/84'/0'/0'/0/0",
        msg,
      );
      return `length=${mac.byteLength}`;
    });
    await runTest('eciesEncrypt+Decrypt', async () => {
      const msg = new Uint8Array([1, 2, 3, 4, 5]).buffer;
      const encrypted = await KosSigner.eciesEncrypt(
        TEST_MNEMONIC,
        '',
        true,
        0,
        msg,
      );
      const decrypted = await KosSigner.eciesDecrypt(
        TEST_MNEMONIC,
        '',
        true,
        0,
        encrypted,
      );
      return `match=${buffersEqual(decrypted, msg)}`;
    });
    await runTest('signEcdsa', async () => {
      const msg = new Uint8Array(32).fill(0xab).buffer;
      return KosSigner.signEcdsa(
        TEST_MNEMONIC,
        '',
        true,
        0,
        "m/84'/0'/0'/0/0",
        msg,
      );
    });
  }, [runTest]);

  return (
    <SafeAreaView style={styles.container}>
      <Text style={styles.title}>kos-craby example</Text>
      <View style={styles.buttons}>
        <Button title="Run KosCraby tests" onPress={runKosCrabyTests} />
        <View style={styles.spacer} />
        <Button title="Run KosNumbers tests" onPress={runKosNumbersTests} />
        <View style={styles.spacer} />
        <Button title="Run KosSigner tests" onPress={runKosSignerTests} />
      </View>
      <ScrollView style={styles.logs}>
        {logs.map((line, i) => (
          <View key={i}>
            <Text style={styles.line}>{line}</Text>
          </View>
        ))}
      </ScrollView>
    </SafeAreaView>
  );
}

function formatResult(value: unknown): string {
  if (value == null) {
    return String(value);
  }
  if (typeof value === 'object') {
    if (value instanceof ArrayBuffer) {
      return `ArrayBuffer(${value.byteLength})`;
    }
    return JSON.stringify(value);
  }
  return String(value);
}

function buffersEqual(a: ArrayBuffer, b: ArrayBuffer): boolean {
  if (a.byteLength !== b.byteLength) {
    return false;
  }
  const ua = new Uint8Array(a);
  const ub = new Uint8Array(b);
  return ua.every((byte, i) => byte === ub[i]);
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    padding: 16,
  },
  title: {
    fontSize: 20,
    fontWeight: 'bold',
    marginBottom: 12,
  },
  buttons: {
    marginBottom: 12,
  },
  spacer: {
    height: 8,
  },
  logs: {
    flex: 1,
    backgroundColor: '#f0f0f0',
    borderRadius: 8,
    padding: 8,
  },
  line: {
    fontSize: 12,
    fontFamily: 'monospace',
    marginBottom: 4,
  },
});
