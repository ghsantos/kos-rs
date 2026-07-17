use std::str::FromStr;

use anyhow::anyhow;
use bigdecimal::BigDecimal;
use craby::prelude::*;
use num_bigint::BigInt;
use num_traits::{One, Signed, ToPrimitive, Zero};

use crate::convert::*;
use crate::ffi::bridging::*;
use crate::generated::*;

pub struct KosNumbers {
    ctx: Context,
}

#[craby_module]
impl KosNumbersSpec for KosNumbers {
    fn big_number_new(&mut self, value: &str) -> Promise<BigNumber> {
        let parsed = BigDecimal::from_str(value)
            .map_err(|_| anyhow!("invalid big number format"))?;
        promise::resolve(bigdecimal_to_big_number(parsed))
    }

    fn big_number_new_zero(&mut self) -> BigNumber {
        BigNumber {
            digits: vec![0.0],
            scale: "0".to_string(),
            sign: Sign::NoSign,
        }
    }

    fn big_number_string(&mut self, value: BigNumber) -> String {
        let decimal = big_number_to_bigdecimal(&value).unwrap_or_default();
        decimal.with_scale(32).normalized().to_plain_string()
    }

    fn big_number_add(&mut self, lhs: BigNumber, rhs: BigNumber) -> Promise<BigNumber> {
        let left = big_number_to_bigdecimal(&lhs)?;
        let right = big_number_to_bigdecimal(&rhs)?;
        promise::resolve(bigdecimal_to_big_number(left + right))
    }

    fn big_number_subtract(&mut self, lhs: BigNumber, rhs: BigNumber) -> Promise<BigNumber> {
        let left = big_number_to_bigdecimal(&lhs)?;
        let right = big_number_to_bigdecimal(&rhs)?;
        promise::resolve(bigdecimal_to_big_number(left - right))
    }

    fn big_number_multiply(&mut self, lhs: BigNumber, rhs: BigNumber) -> Promise<BigNumber> {
        let left = big_number_to_bigdecimal(&lhs)?;
        let right = big_number_to_bigdecimal(&rhs)?;
        promise::resolve(bigdecimal_to_big_number(left * right))
    }

    fn big_number_divide(&mut self, lhs: BigNumber, rhs: BigNumber) -> Promise<BigNumber> {
        let left = big_number_to_bigdecimal(&lhs)?;
        let right = big_number_to_bigdecimal(&rhs)?;
        promise::resolve(bigdecimal_to_big_number(left / right))
    }

    fn big_number_pow(&mut self, base: BigNumber, exponent: BigNumber) -> Promise<BigNumber> {
        let exp = big_number_to_bigdecimal(&exponent)?;
        if exp.is_negative() {
            return promise::reject("exponent must be non-negative");
        }
        let exp_u32 = exp
            .to_u32()
            .ok_or_else(|| anyhow!("exponent too large"))?;

        let base_dec = big_number_to_bigdecimal(&base)?;
        if base_dec.is_zero() || base_dec.is_one() {
            return promise::resolve(base);
        }

        let (decimal_as_bigint, scale) = base_dec.into_bigint_and_scale();
        let mut result = BigInt::one();
        for _ in 0..exp_u32 {
            result *= &decimal_as_bigint;
        }

        promise::resolve(bigdecimal_to_big_number(BigDecimal::new(
            result,
            scale * exp_u32 as i64,
        )))
    }

    fn big_number_is_equal(&mut self, lhs: BigNumber, rhs: BigNumber) -> Boolean {
        match (big_number_to_bigdecimal(&lhs), big_number_to_bigdecimal(&rhs)) {
            (Ok(left), Ok(right)) => left == right,
            _ => false,
        }
    }

    fn big_number_is_gt(&mut self, lhs: BigNumber, rhs: BigNumber) -> Boolean {
        match (big_number_to_bigdecimal(&lhs), big_number_to_bigdecimal(&rhs)) {
            (Ok(left), Ok(right)) => left > right,
            _ => false,
        }
    }

    fn big_number_is_gte(&mut self, lhs: BigNumber, rhs: BigNumber) -> Boolean {
        match (big_number_to_bigdecimal(&lhs), big_number_to_bigdecimal(&rhs)) {
            (Ok(left), Ok(right)) => left >= right,
            _ => false,
        }
    }

    fn big_number_is_lt(&mut self, lhs: BigNumber, rhs: BigNumber) -> Boolean {
        match (big_number_to_bigdecimal(&lhs), big_number_to_bigdecimal(&rhs)) {
            (Ok(left), Ok(right)) => left < right,
            _ => false,
        }
    }

    fn big_number_is_lte(&mut self, lhs: BigNumber, rhs: BigNumber) -> Boolean {
        match (big_number_to_bigdecimal(&lhs), big_number_to_bigdecimal(&rhs)) {
            (Ok(left), Ok(right)) => left <= right,
            _ => false,
        }
    }

    fn big_number_absolute(&mut self, value: BigNumber) -> Promise<BigNumber> {
        let val = big_number_to_bigdecimal(&value)?;
        promise::resolve(bigdecimal_to_big_number(val.abs()))
    }

    fn big_number_is_zero(&mut self, value: BigNumber) -> Boolean {
        big_number_to_bigdecimal(&value)
            .map(|v| v.is_zero())
            .unwrap_or(false)
    }

    fn big_number_increment(&mut self, value: BigNumber) -> Promise<BigNumber> {
        let val = big_number_to_bigdecimal(&value)?;
        promise::resolve(bigdecimal_to_big_number(val + BigDecimal::one()))
    }

    fn big_number_decrement(&mut self, value: BigNumber) -> Promise<BigNumber> {
        let val = big_number_to_bigdecimal(&value)?;
        promise::resolve(bigdecimal_to_big_number(val - BigDecimal::one()))
    }

    fn big_number_is_positive(&mut self, value: BigNumber) -> Boolean {
        big_number_to_bigdecimal(&value)
            .map(|v| v.is_positive())
            .unwrap_or(false)
    }

    fn big_number_is_negative(&mut self, value: BigNumber) -> Boolean {
        big_number_to_bigdecimal(&value)
            .map(|v| v.is_negative())
            .unwrap_or(false)
    }
}
