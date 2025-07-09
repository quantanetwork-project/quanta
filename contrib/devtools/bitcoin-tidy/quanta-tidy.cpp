// Copyright (c) 2023 Bitcoin Developers
// Copyright (c) 2025 Takeshi Nakamoto
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include "nontrivial-threadlocal.h"

#include <clang-tidy/ClangTidyModule.h>
#include <clang-tidy/ClangTidyModuleRegistry.h>

class QuantaModule final : public clang::tidy::ClangTidyModule
{
public:
    void addCheckFactories(clang::tidy::ClangTidyCheckFactories& CheckFactories) override
    {
        CheckFactories.registerCheck<quanta::NonTrivialThreadLocal>("quanta-nontrivial-threadlocal");
    }
};

static clang::tidy::ClangTidyModuleRegistry::Add<QuantaModule>
    X("quanta-module", "Adds quanta checks.");

volatile int QuantaModuleAnchorSource = 0;
