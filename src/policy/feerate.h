// Copyright (c) 2009-2010 Satoshi Nakamoto
// Copyright (c) 2025 Takeshi Nakamoto
// Copyright (c) 2009-2022 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef QUANTA_POLICY_FEERATE_H
#define QUANTA_POLICY_FEERATE_H

#include <consensus/amount.h>
#include <serialize.h>


#include <cstdint>
#include <string>
#include <type_traits>

const std::string CURRENCY_UNIT = "QNTA"; // One formatted unit
const std::string CURRENCY_ATOM = "tak"; // One indivisible minimum value unit

/* Used to determine type of fee estimation requested */
enum class FeeEstimateMode {
    UNSET,        //!< Use default settings based on other criteria
    ECONOMICAL,   //!< Force estimateSmartFee to use non-conservative estimates
    CONSERVATIVE, //!< Force estimateSmartFee to use conservative estimates
    QNTA_KVB,      //!< Use QNTA/kvB fee rate unit
    TAK_VB,       //!< Use tak/vB fee rate unit
};

/**
 * Fee rate in takeshis per kilovirtualbyte: CAmount / kvB
 */
class CFeeRate
{
private:
    /** Fee rate in tak/kvB (takeshis per 1000 virtualbytes) */
    CAmount nTakeshisPerK;

public:
    /** Fee rate of 0 takeshis per kvB */
    CFeeRate() : nTakeshisPerK(0) { }
    template<std::integral I> // Disallow silent float -> int conversion
    explicit CFeeRate(const I _nTakeshisPerK): nTakeshisPerK(_nTakeshisPerK) {
    }

    /**
     * Construct a fee rate from a fee in takeshis and a vsize in vB.
     *
     * param@[in]   nFeePaid    The fee paid by a transaction, in takeshis
     * param@[in]   num_bytes   The vsize of a transaction, in vbytes
     */
    CFeeRate(const CAmount& nFeePaid, uint32_t num_bytes);

    /**
     * Return the fee in takeshis for the given vsize in vbytes.
     * If the calculated fee would have fractional takeshis, then the
     * returned fee will always be rounded up to the nearest takeshi.
     */
    CAmount GetFee(uint32_t num_bytes) const;

    /**
     * Return the fee in takeshis for a vsize of 1000 vbytes
     */
    CAmount GetFeePerK() const { return nTakeshisPerK; }
    friend bool operator<(const CFeeRate& a, const CFeeRate& b) { return a.nTakeshisPerK < b.nTakeshisPerK; }
    friend bool operator>(const CFeeRate& a, const CFeeRate& b) { return a.nTakeshisPerK > b.nTakeshisPerK; }
    friend bool operator==(const CFeeRate& a, const CFeeRate& b) { return a.nTakeshisPerK == b.nTakeshisPerK; }
    friend bool operator<=(const CFeeRate& a, const CFeeRate& b) { return a.nTakeshisPerK <= b.nTakeshisPerK; }
    friend bool operator>=(const CFeeRate& a, const CFeeRate& b) { return a.nTakeshisPerK >= b.nTakeshisPerK; }
    friend bool operator!=(const CFeeRate& a, const CFeeRate& b) { return a.nTakeshisPerK != b.nTakeshisPerK; }
    CFeeRate& operator+=(const CFeeRate& a) { nTakeshisPerK += a.nTakeshisPerK; return *this; }
    std::string ToString(const FeeEstimateMode& fee_estimate_mode = FeeEstimateMode::QNTA_KVB) const;
    friend CFeeRate operator*(const CFeeRate& f, int a) { return CFeeRate(a * f.nTakeshisPerK); }
    friend CFeeRate operator*(int a, const CFeeRate& f) { return CFeeRate(a * f.nTakeshisPerK); }

    SERIALIZE_METHODS(CFeeRate, obj) { READWRITE(obj.nTakeshisPerK); }
};

#endif // QUANTA_POLICY_FEERATE_H
