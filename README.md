<!-- Changes for Nagi (amdgpu-wddm): Copyright (c) 2026 D-Ogi. PolyForm Noncommercial License 1.0.0, see NOTICE. -->

> **amdgpu-wddm fork.** This branch, `amdgpu-wddm/main`, is the dxbc-spirv source of the Direct3D 11 engine `amdgpu_wddm_dxvk.dll` of Nagi (amdgpu-wddm), plus this note. The DXVK fork pins it as a subproject. The Direct3D 12 engine does not build from this branch: dxil-spirv pins the upstream dxbc-spirv, and the terms at that pin are the MIT terms of its authors. The driver project is https://github.com/D-Ogi/amdgpu-wddm. The upstream project is https://github.com/doitsujin/dxbc-spirv; its README follows unchanged.
>
> **License.** dxbc-spirv keeps the MIT license of its authors ([LICENSE](LICENSE)), and every file that this fork does not change keeps it. The files that D-Ogi added or changed are under the PolyForm Noncommercial License 1.0.0 ([LICENSE.PolyForm-Noncommercial-1.0.0](LICENSE.PolyForm-Noncommercial-1.0.0)), the license of the driver project. Private persons, universities, public institutions and charities use them at no cost; a company needs a separate agreement with D-Ogi. Write to the GitHub profile of the author, https://github.com/D-Ogi, about a paid license; the project has no mail address. [NOTICE](NOTICE) holds the complete statement, with the permission for videos, streams, reviews and benchmarks, and the rule for the name, the logo and the mascot. Revision `9e65e4e87e4b0fab2fdd5a32fca394ff735a75b2` and every earlier revision keep the MIT terms for the changes of D-Ogi, which covers every driver release up to and including `tester.39v10`.

---

# dxbc-spirv

An SSA-based compiler for Direct3D Shader Models 5.1 and older.

This implements a custom IR, which can be trivially lowered to SPIR-V or translated to other, similar IRs.
Please refer to the [documentation](https://github.com/doitsujin/dxbc-spirv/blob/main/ir/ir.md) for an
instruction reference.

## Feature support

### DXBC
- Minimum precision is supported, with both `min10float` and `min16float` being lowered to
a 16-bit or 32-bit floating point type depending on the provided compile options.
Min-precision integer types are lowered to 16 or 32-bit integers accordingly.

- Shader Model 5.1 resource declarations and dynamic descriptor indexing are supported.

- Shader Model 5.0 interfaces and class linkage are supported, but require a very specific
data layout to pass in instance data and function table indices.

### SPIR-V
- The built-in SPIR-V lowering targets SPIR-V 1.6 with the Vulkan memory model, and
  optionally `SPV_KHR_float_controls2` depending on device capabilities. Backwards
  compatibility to older SPIR-V versions is not a priority and not planned.

## Building

```
meson setup builddir

# To enable building command line tools
meson configure -Denable_tools=true

cd builddir
ninja
```

## Tools

### Disassembler

This project provides a custom DXBC disassembler for debugging purposes. Its output does
**not** match that of d3dcompiler in that it does not parse resource metadata or shader
statistics, and some instruction or enum names may differ, however the overall structure
and instruction format are similar.

Usage:

```
./dxbc_disasm shader.dxbc
```

### Compiler

To compile a standalone DXBC shader to a SPIR-V binary, run:

```
./dxbc_compiler shader.dxbc --spv shader.spv
```

Please note that the resulting SPIR-V binary is likely not useful as-is due to the way
resources and shader I/O are lowered. This is primarily intended for debug and validation
purposes, applications should instead use dxbc-spirv as a library and implement custom
lowering passes.

To view the internal IR for a shader, run:

```
./dxbc_compiler shader.dxbc --ir-asm | less -R
```
