# Libraries

| Name                     | Description |
|--------------------------|-------------|
| *libquanta_cli*         | RPC client functionality used by *quanta-cli* executable |
| *libquanta_common*      | Home for common functionality shared by different executables and libraries. Similar to *libquanta_util*, but higher-level (see [Dependencies](#dependencies)). |
| *libquanta_consensus*   | Consensus functionality used by *libquanta_node* and *libquanta_wallet*. |
| *libquanta_crypto*      | Hardware-optimized functions for data encryption, hashing, message authentication, and key derivation. |
| *libquanta_kernel*      | Consensus engine and support library used for validation by *libquanta_node*. |
| *libquantaqt*           | GUI functionality used by *quanta-qt* and *quanta-gui* executables. |
| *libquanta_ipc*         | IPC functionality used by *quanta-node*, *quanta-wallet*, *quanta-gui* executables to communicate when [`-DENABLE_IPC=ON`](multiprocess.md) is used. |
| *libquanta_node*        | P2P and RPC server functionality used by *quantad* and *quanta-qt* executables. |
| *libquanta_util*        | Home for common functionality shared by different executables and libraries. Similar to *libquanta_common*, but lower-level (see [Dependencies](#dependencies)). |
| *libquanta_wallet*      | Wallet functionality used by *quantad* and *quanta-wallet* executables. |
| *libquanta_wallet_tool* | Lower-level wallet functionality used by *quanta-wallet* executable. |
| *libquanta_zmq*         | [ZeroMQ](../zmq.md) functionality used by *quantad* and *quanta-qt* executables. |

## Conventions

- Most libraries are internal libraries and have APIs which are completely unstable! There are few or no restrictions on backwards compatibility or rules about external dependencies. An exception is *libquanta_kernel*, which, at some future point, will have a documented external interface.

- Generally each library should have a corresponding source directory and namespace. Source code organization is a work in progress, so it is true that some namespaces are applied inconsistently, and if you look at [`add_library(quanta_* ...)`](../../src/CMakeLists.txt) lists you can see that many libraries pull in files from outside their source directory. But when working with libraries, it is good to follow a consistent pattern like:

  - *libquanta_node* code lives in `src/node/` in the `node::` namespace
  - *libquanta_wallet* code lives in `src/wallet/` in the `wallet::` namespace
  - *libquanta_ipc* code lives in `src/ipc/` in the `ipc::` namespace
  - *libquanta_util* code lives in `src/util/` in the `util::` namespace
  - *libquanta_consensus* code lives in `src/consensus/` in the `Consensus::` namespace

## Dependencies

- Libraries should minimize what other libraries they depend on, and only reference symbols following the arrows shown in the dependency graph below:

<table><tr><td>

```mermaid

%%{ init : { "flowchart" : { "curve" : "basis" }}}%%

graph TD;

quanta-cli[quanta-cli]-->libquanta_cli;

quantad[quantad]-->libquanta_node;
quantad[quantad]-->libquanta_wallet;

quanta-qt[quanta-qt]-->libquanta_node;
quanta-qt[quanta-qt]-->libquantaqt;
quanta-qt[quanta-qt]-->libquanta_wallet;

quanta-wallet[quanta-wallet]-->libquanta_wallet;
quanta-wallet[quanta-wallet]-->libquanta_wallet_tool;

libquanta_cli-->libquanta_util;
libquanta_cli-->libquanta_common;

libquanta_consensus-->libquanta_crypto;

libquanta_common-->libquanta_consensus;
libquanta_common-->libquanta_crypto;
libquanta_common-->libquanta_util;

libquanta_kernel-->libquanta_consensus;
libquanta_kernel-->libquanta_crypto;
libquanta_kernel-->libquanta_util;

libquanta_node-->libquanta_consensus;
libquanta_node-->libquanta_crypto;
libquanta_node-->libquanta_kernel;
libquanta_node-->libquanta_common;
libquanta_node-->libquanta_util;

libquantaqt-->libquanta_common;
libquantaqt-->libquanta_util;

libquanta_util-->libquanta_crypto;

libquanta_wallet-->libquanta_common;
libquanta_wallet-->libquanta_crypto;
libquanta_wallet-->libquanta_util;

libquanta_wallet_tool-->libquanta_wallet;
libquanta_wallet_tool-->libquanta_util;

classDef bold stroke-width:2px, font-weight:bold, font-size: smaller;
class quanta-qt,quantad,quanta-cli,quanta-wallet bold
```
</td></tr><tr><td>

**Dependency graph**. Arrows show linker symbol dependencies. *Crypto* lib depends on nothing. *Util* lib is depended on by everything. *Kernel* lib depends only on consensus, crypto, and util.

</td></tr></table>

- The graph shows what _linker symbols_ (functions and variables) from each library other libraries can call and reference directly, but it is not a call graph. For example, there is no arrow connecting *libquanta_wallet* and *libquanta_node* libraries, because these libraries are intended to be modular and not depend on each other's internal implementation details. But wallet code is still able to call node code indirectly through the `interfaces::Chain` abstract class in [`interfaces/chain.h`](../../src/interfaces/chain.h) and node code calls wallet code through the `interfaces::ChainClient` and `interfaces::Chain::Notifications` abstract classes in the same file. In general, defining abstract classes in [`src/interfaces/`](../../src/interfaces/) can be a convenient way of avoiding unwanted direct dependencies or circular dependencies between libraries.

- *libquanta_crypto* should be a standalone dependency that any library can depend on, and it should not depend on any other libraries itself.

- *libquanta_consensus* should only depend on *libquanta_crypto*, and all other libraries besides *libquanta_crypto* should be allowed to depend on it.

- *libquanta_util* should be a standalone dependency that any library can depend on, and it should not depend on other libraries except *libquanta_crypto*. It provides basic utilities that fill in gaps in the C++ standard library and provide lightweight abstractions over platform-specific features. Since the util library is distributed with the kernel and is usable by kernel applications, it shouldn't contain functions that external code shouldn't call, like higher level code targeted at the node or wallet. (*libquanta_common* is a better place for higher level code, or code that is meant to be used by internal applications only.)

- *libquanta_common* is a home for miscellaneous shared code used by different Quanta Core applications. It should not depend on anything other than *libquanta_util*, *libquanta_consensus*, and *libquanta_crypto*.

- *libquanta_kernel* should only depend on *libquanta_util*, *libquanta_consensus*, and *libquanta_crypto*.

- The only thing that should depend on *libquanta_kernel* internally should be *libquanta_node*. GUI and wallet libraries *libquantaqt* and *libquanta_wallet* in particular should not depend on *libquanta_kernel* and the unneeded functionality it would pull in, like block validation. To the extent that GUI and wallet code need scripting and signing functionality, they should be able to get it from *libquanta_consensus*, *libquanta_common*, *libquanta_crypto*, and *libquanta_util*, instead of *libquanta_kernel*.

- GUI, node, and wallet code internal implementations should all be independent of each other, and the *libquantaqt*, *libquanta_node*, *libquanta_wallet* libraries should never reference each other's symbols. They should only call each other through [`src/interfaces/`](../../src/interfaces/) abstract interfaces.

## Work in progress

- Validation code is moving from *libquanta_node* to *libquanta_kernel* as part of [The libquantakernel Project #27587](https://github.com/bitcoin/bitcoin/issues/27587)
