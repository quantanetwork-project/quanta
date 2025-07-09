// Copyright (c) 2011-2020 The Bitcoin Core developers
// Copyright (c) 2025 Takeshi Nakamoto
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef QUANTA_QT_QUANTAADDRESSVALIDATOR_H
#define QUANTA_QT_QUANTAADDRESSVALIDATOR_H

#include <QValidator>

/** Base58 entry widget validator, checks for valid characters and
 * removes some whitespace.
 */
class QuantaAddressEntryValidator : public QValidator
{
    Q_OBJECT

public:
    explicit QuantaAddressEntryValidator(QObject *parent);

    State validate(QString &input, int &pos) const override;
};

/** Quanta address widget validator, checks for a valid quanta address.
 */
class QuantaAddressCheckValidator : public QValidator
{
    Q_OBJECT

public:
    explicit QuantaAddressCheckValidator(QObject *parent);

    State validate(QString &input, int &pos) const override;
};

#endif // QUANTA_QT_QUANTAADDRESSVALIDATOR_H
