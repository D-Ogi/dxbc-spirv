// Copyright (c) 2026 D-Ogi
// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "../../dxbc/dxbc_parser.h"
#include "../../dxbc/dxbc_types.h"

#include <array>
#include <cstring>
#include <vector>

#include "../test_common.h"

namespace dxbc_spv::tests::dxbc {

using namespace dxbc_spv::dxbc;

/* Interface declarations longer than 127 dwords.
 *
 * d3d12TokenizedProgramFormat.hpp, "Interface Declaration":
 *
 *   [30:24] Instruction length in DWORDs including the opcode token.
 *   [31]    0 normally. 1 if extended operand definition, meaning next DWORD
 *           contains extended operand description.  If it is extended, then
 *           it contains the actual instruction length in DWORDs, since
 *           it may not fit into 7 bits if enough types are used.
 *
 * The arrays below are the dcl_interface instructions that fxc 10.0.26100.0
 * emits for a ps_5_0 shader with one interface and N classes that implement
 * it. The opcode token holds the length truncated to 7 bits, the extended bit
 * is set, and the dword after it holds the real length, which counts the
 * opcode token and the length dword itself.
 */
  /* len7=49 ext=1 real length=305 */
  static const std::array<uint32_t, 305u> g_dclInterface300 = {{
    0xB1000092u, 0x00000131u, 0x00000000u, 0x00000001u, 0x0001012Cu, 0x00000000u, 0x00000001u, 0x00000002u,
    0x00000003u, 0x00000004u, 0x00000005u, 0x00000006u, 0x00000007u, 0x00000008u, 0x00000009u, 0x0000000Au,
    0x0000000Bu, 0x0000000Cu, 0x0000000Du, 0x0000000Eu, 0x0000000Fu, 0x00000010u, 0x00000011u, 0x00000012u,
    0x00000013u, 0x00000014u, 0x00000015u, 0x00000016u, 0x00000017u, 0x00000018u, 0x00000019u, 0x0000001Au,
    0x0000001Bu, 0x0000001Cu, 0x0000001Du, 0x0000001Eu, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x00000022u,
    0x00000023u, 0x00000024u, 0x00000025u, 0x00000026u, 0x00000027u, 0x00000028u, 0x00000029u, 0x0000002Au,
    0x0000002Bu, 0x0000002Cu, 0x0000002Du, 0x0000002Eu, 0x0000002Fu, 0x00000030u, 0x00000031u, 0x00000032u,
    0x00000033u, 0x00000034u, 0x00000035u, 0x00000036u, 0x00000037u, 0x00000038u, 0x00000039u, 0x0000003Au,
    0x0000003Bu, 0x0000003Cu, 0x0000003Du, 0x0000003Eu, 0x0000003Fu, 0x00000040u, 0x00000041u, 0x00000042u,
    0x00000043u, 0x00000044u, 0x00000045u, 0x00000046u, 0x00000047u, 0x00000048u, 0x00000049u, 0x0000004Au,
    0x0000004Bu, 0x0000004Cu, 0x0000004Du, 0x0000004Eu, 0x0000004Fu, 0x00000050u, 0x00000051u, 0x00000052u,
    0x00000053u, 0x00000054u, 0x00000055u, 0x00000056u, 0x00000057u, 0x00000058u, 0x00000059u, 0x0000005Au,
    0x0000005Bu, 0x0000005Cu, 0x0000005Du, 0x0000005Eu, 0x0000005Fu, 0x00000060u, 0x00000061u, 0x00000062u,
    0x00000063u, 0x00000064u, 0x00000065u, 0x00000066u, 0x00000067u, 0x00000068u, 0x00000069u, 0x0000006Au,
    0x0000006Bu, 0x0000006Cu, 0x0000006Du, 0x0000006Eu, 0x0000006Fu, 0x00000070u, 0x00000071u, 0x00000072u,
    0x00000073u, 0x00000074u, 0x00000075u, 0x00000076u, 0x00000077u, 0x00000078u, 0x00000079u, 0x0000007Au,
    0x0000007Bu, 0x0000007Cu, 0x0000007Du, 0x0000007Eu, 0x0000007Fu, 0x00000080u, 0x00000081u, 0x00000082u,
    0x00000083u, 0x00000084u, 0x00000085u, 0x00000086u, 0x00000087u, 0x00000088u, 0x00000089u, 0x0000008Au,
    0x0000008Bu, 0x0000008Cu, 0x0000008Du, 0x0000008Eu, 0x0000008Fu, 0x00000090u, 0x00000091u, 0x00000092u,
    0x00000093u, 0x00000094u, 0x00000095u, 0x00000096u, 0x00000097u, 0x00000098u, 0x00000099u, 0x0000009Au,
    0x0000009Bu, 0x0000009Cu, 0x0000009Du, 0x0000009Eu, 0x0000009Fu, 0x000000A0u, 0x000000A1u, 0x000000A2u,
    0x000000A3u, 0x000000A4u, 0x000000A5u, 0x000000A6u, 0x000000A7u, 0x000000A8u, 0x000000A9u, 0x000000AAu,
    0x000000ABu, 0x000000ACu, 0x000000ADu, 0x000000AEu, 0x000000AFu, 0x000000B0u, 0x000000B1u, 0x000000B2u,
    0x000000B3u, 0x000000B4u, 0x000000B5u, 0x000000B6u, 0x000000B7u, 0x000000B8u, 0x000000B9u, 0x000000BAu,
    0x000000BBu, 0x000000BCu, 0x000000BDu, 0x000000BEu, 0x000000BFu, 0x000000C0u, 0x000000C1u, 0x000000C2u,
    0x000000C3u, 0x000000C4u, 0x000000C5u, 0x000000C6u, 0x000000C7u, 0x000000C8u, 0x000000C9u, 0x000000CAu,
    0x000000CBu, 0x000000CCu, 0x000000CDu, 0x000000CEu, 0x000000CFu, 0x000000D0u, 0x000000D1u, 0x000000D2u,
    0x000000D3u, 0x000000D4u, 0x000000D5u, 0x000000D6u, 0x000000D7u, 0x000000D8u, 0x000000D9u, 0x000000DAu,
    0x000000DBu, 0x000000DCu, 0x000000DDu, 0x000000DEu, 0x000000DFu, 0x000000E0u, 0x000000E1u, 0x000000E2u,
    0x000000E3u, 0x000000E4u, 0x000000E5u, 0x000000E6u, 0x000000E7u, 0x000000E8u, 0x000000E9u, 0x000000EAu,
    0x000000EBu, 0x000000ECu, 0x000000EDu, 0x000000EEu, 0x000000EFu, 0x000000F0u, 0x000000F1u, 0x000000F2u,
    0x000000F3u, 0x000000F4u, 0x000000F5u, 0x000000F6u, 0x000000F7u, 0x000000F8u, 0x000000F9u, 0x000000FAu,
    0x000000FBu, 0x000000FCu, 0x000000FDu, 0x000000FEu, 0x000000FFu, 0x00000100u, 0x00000101u, 0x00000102u,
    0x00000103u, 0x00000104u, 0x00000105u, 0x00000106u, 0x00000107u, 0x00000108u, 0x00000109u, 0x0000010Au,
    0x0000010Bu, 0x0000010Cu, 0x0000010Du, 0x0000010Eu, 0x0000010Fu, 0x00000110u, 0x00000111u, 0x00000112u,
    0x00000113u, 0x00000114u, 0x00000115u, 0x00000116u, 0x00000117u, 0x00000118u, 0x00000119u, 0x0000011Au,
    0x0000011Bu, 0x0000011Cu, 0x0000011Du, 0x0000011Eu, 0x0000011Fu, 0x00000120u, 0x00000121u, 0x00000122u,
    0x00000123u, 0x00000124u, 0x00000125u, 0x00000126u, 0x00000127u, 0x00000128u, 0x00000129u, 0x0000012Au,
    0x0000012Bu,
  }};


void testDxbcParserExtendedInstructionLength() {
  util::ByteReader reader(g_dclInterface300.data(),
    g_dclInterface300.size() * sizeof(uint32_t));

  OpToken token(reader);

  ok(bool(token));
  ok(token.getOpCode() == OpCode::eDclInterface);

  /* The truncated 7-bit field is 49, the extended bit is set, and the real
   * length is 305. Checked against the raw dwords, so that this test compiles
   * against a parser without the extended-length decode as well. */
  ok((g_dclInterface300.at(0u) & (1u << 31)) != 0u);
  ok(util::bextract(g_dclInterface300.at(0u), 24u, 7u) == 49u);
  ok(g_dclInterface300.at(1u) == 305u);
  ok(token.getLength() == g_dclInterface300.size());
  ok(token.getLength() == 305u);

  /* The length dword is consumed, not left in the stream. */
  ok(reader.getRemaining() == (g_dclInterface300.size() - 2u) * sizeof(uint32_t));
}


/* Writes one opcode token and reads the emitted dwords back. */
static std::vector<uint32_t> encodeOpToken(const OpToken& token) {
  util::ByteWriter writer;

  if (!token.write(writer))
    return { };

  auto bytes = std::move(writer).extract();

  std::vector<uint32_t> dwords(bytes.size() / sizeof(uint32_t));
  std::memcpy(dwords.data(), bytes.data(), dwords.size() * sizeof(uint32_t));
  return dwords;
}


void testDxbcParserExtendedLengthRoundTrip() {
  util::ByteReader reader(g_dclInterface300.data(),
    g_dclInterface300.size() * sizeof(uint32_t));

  OpToken token(reader);

  auto encoded = encodeOpToken(token);

  ok(encoded.size() == 2u);
  ok(encoded.at(0u) == g_dclInterface300.at(0u));
  ok(encoded.at(1u) == g_dclInterface300.at(1u));

  /* setLength on an extended-length opcode keeps the pair consistent. */
  OpToken built(OpCode::eDclInterface);
  built.setLength(305u);
  ok(built.getLength() == 305u);

  auto builtDwords = encodeOpToken(built);
  ok(builtDwords.size() == 2u);
  ok((builtDwords.at(0u) & (1u << 31)) != 0u);
  ok(util::bextract(builtDwords.at(0u), 24u, 7u) == 49u);
  ok(builtDwords.at(1u) == 305u);

  /* A length that fits in 7 bits needs no extended dword. */
  built.setLength(4u);
  ok(built.getLength() == 4u);

  auto shortDwords = encodeOpToken(built);
  ok(shortDwords.size() == 1u);
  ok((shortDwords.at(0u) & (1u << 31)) == 0u);
  ok(util::bextract(shortDwords.at(0u), 24u, 7u) == 4u);
}


void testDxbcParserLargeOperandCount() {
  util::ByteReader reader(g_dclInterface300.data(),
    g_dclInterface300.size() * sizeof(uint32_t));

  ShaderInfo info(ShaderType::ePixel, 5u, 0u, 2u);
  Instruction op(reader, info);

  ok(bool(op));
  ok(op.getOpToken().getOpCode() == OpCode::eDclInterface);

  /* Three immediate operands from the layout: the interface identifier, the
   * expected function table length, and the table/array length token. The
   * 300 function table identifiers follow as extra operands. */
  ok(op.getImmCount() == 3u);
  ok(op.getExtraCount() == 300u);

  ok(op.getImm(2u).getImmediate<uint32_t>(0u) == g_dclInterface300.at(4u));

  /* Every identifier must still be reachable past operand 255. fxc emits the
   * identifiers 0 to 299 in order for this shader. */
  for (uint32_t i = 0u; i < op.getExtraCount(); i++) {
    ok(op.getExtra(i).getImmediate<uint32_t>(0u) == g_dclInterface300.at(i + 5u));
    ok(op.getExtra(i).getImmediate<uint32_t>(0u) == i);
  }

  ok(op.getExtra(op.getExtraCount() - 1u).getImmediate<uint32_t>(0u) == 299u);
}

}
