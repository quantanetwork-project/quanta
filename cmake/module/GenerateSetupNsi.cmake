# Copyright (c) 2023-present The Bitcoin Core developers
# Copyright (c) 2025 Takeshi Nakamoto
# Distributed under the MIT software license, see the accompanying
# file COPYING or https://opensource.org/license/mit/.

function(generate_setup_nsi)
  set(abs_top_srcdir ${PROJECT_SOURCE_DIR})
  set(abs_top_builddir ${PROJECT_BINARY_DIR})
  set(CLIENT_URL ${PROJECT_HOMEPAGE_URL})
  set(CLIENT_TARNAME "quanta")
  set(QUANTA_WRAPPER_NAME "quanta")
  set(QUANTA_GUI_NAME "quanta-qt")
  set(QUANTA_DAEMON_NAME "quantad")
  set(QUANTA_CLI_NAME "quanta-cli")
  set(QUANTA_TX_NAME "quanta-tx")
  set(QUANTA_WALLET_TOOL_NAME "quanta-wallet")
  set(QUANTA_TEST_NAME "test_quanta")
  set(EXEEXT ${CMAKE_EXECUTABLE_SUFFIX})
  configure_file(${PROJECT_SOURCE_DIR}/share/setup.nsi.in ${PROJECT_BINARY_DIR}/quanta-win64-setup.nsi USE_SOURCE_PERMISSIONS @ONLY)
endfunction()
