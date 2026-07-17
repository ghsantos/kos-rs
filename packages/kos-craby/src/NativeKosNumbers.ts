import type { NativeModule } from 'craby-modules';
import { NativeModuleRegistry } from 'craby-modules';

export enum Sign {
  Minus = 'minus',
  NoSign = 'noSign',
  Plus = 'plus',
}

export interface BigNumber {
  readonly digits: number[];
  readonly scale: string;
  readonly sign: Sign;
}

export interface Spec extends NativeModule {
  bigNumberNew(value: string): Promise<BigNumber>;
  bigNumberNewZero(): BigNumber;
  bigNumberString(value: BigNumber): string;

  bigNumberAdd(lhs: BigNumber, rhs: BigNumber): Promise<BigNumber>;
  bigNumberSubtract(lhs: BigNumber, rhs: BigNumber): Promise<BigNumber>;
  bigNumberMultiply(lhs: BigNumber, rhs: BigNumber): Promise<BigNumber>;
  bigNumberDivide(lhs: BigNumber, rhs: BigNumber): Promise<BigNumber>;
  bigNumberPow(base: BigNumber, exponent: BigNumber): Promise<BigNumber>;

  bigNumberIsEqual(lhs: BigNumber, rhs: BigNumber): boolean;
  bigNumberIsGt(lhs: BigNumber, rhs: BigNumber): boolean;
  bigNumberIsGte(lhs: BigNumber, rhs: BigNumber): boolean;
  bigNumberIsLt(lhs: BigNumber, rhs: BigNumber): boolean;
  bigNumberIsLte(lhs: BigNumber, rhs: BigNumber): boolean;

  bigNumberAbsolute(value: BigNumber): Promise<BigNumber>;
  bigNumberIsZero(value: BigNumber): boolean;
  bigNumberIncrement(value: BigNumber): Promise<BigNumber>;
  bigNumberDecrement(value: BigNumber): Promise<BigNumber>;
  bigNumberIsPositive(value: BigNumber): boolean;
  bigNumberIsNegative(value: BigNumber): boolean;
}

export default NativeModuleRegistry.getEnforcing<Spec>('KosNumbers');
