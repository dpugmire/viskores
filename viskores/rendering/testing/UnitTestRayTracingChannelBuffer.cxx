//============================================================================
//  The contents of this file are covered by the Viskores license. See
//  LICENSE.txt for details.
//
//  By contributing to this file, all contributors agree to the Developer
//  Certificate of Origin Version 1.1 (DCO 1.1) as stated in DCO.txt.
//============================================================================

#include <viskores/cont/ArrayHandle.h>
#include <viskores/cont/ErrorBadValue.h>
#include <viskores/cont/testing/Testing.h>
#include <viskores/rendering/raytracing/ChannelBuffer.h>
#include <viskores/rendering/raytracing/ChannelBufferOperations.h>

#include <limits>

namespace
{

template <typename Function>
void ExpectBadValue(Function function, const char* message)
{
  bool caught = false;
  try
  {
    function();
  }
  catch (const viskores::cont::ErrorBadValue&)
  {
    caught = true;
  }
  VISKORES_TEST_ASSERT(caught, message);
}

void TestRejectsZeroChannels()
{
  // A channel buffer needs at least one value per item to keep its indexing valid.
  ExpectBadValue(
    []() { viskores::rendering::raytracing::ChannelBuffer<viskores::Float32> buffer(0, 4); },
    "ChannelBuffer must reject zero channels");
}

void TestConstructorRejectsOverflow()
{
  // The requested element count cannot be represented by viskores::Id for four channels.
  ExpectBadValue(
    []()
    {
      viskores::rendering::raytracing::ChannelBuffer<viskores::Float32> buffer(
        4, std::numeric_limits<viskores::Id>::max());
    },
    "ChannelBuffer must reject overflowing constructor allocation length");
}

void TestResizeRejectsOverflowWithoutChangingSize()
{
  viskores::rendering::raytracing::ChannelBuffer<viskores::Float32> buffer(4, 1);

  // A failed resize must leave the old size and computed buffer length intact.
  ExpectBadValue([&buffer]() { buffer.Resize(std::numeric_limits<viskores::Id>::max()); },
                 "ChannelBuffer must reject overflowing resize allocation length");
  VISKORES_TEST_ASSERT(buffer.GetSize() == 1, "Rejected resize must preserve the previous size");
  VISKORES_TEST_ASSERT(buffer.GetBufferLength() == 4,
                       "Rejected resize must preserve the previous buffer length");
}

void TestCompactRejectsInvalidSizes()
{
  using Buffer = viskores::rendering::raytracing::ChannelBuffer<viskores::Float32>;
  using Operations = viskores::rendering::raytracing::ChannelBufferOperations;
  Buffer buffer(2, 4);
  viskores::cont::ArrayHandle<viskores::UInt8> masks;
  masks.Allocate(3);

  // The mask must have one entry per source item before offsets are scanned.
  ExpectBadValue(
    [&buffer, &masks]() { Operations::Compact(buffer, masks, 2); },
    "ChannelBuffer compact must reject a mask length that differs from the source size");

  masks.Allocate(4);
  // The requested output count must stay within the source buffer's bounds.
  ExpectBadValue([&buffer, &masks]() { Operations::Compact(buffer, masks, 5); },
                 "ChannelBuffer compact must reject an output size larger than the source size");
  VISKORES_TEST_ASSERT(buffer.GetSize() == 4,
                       "Rejected compaction must preserve the source buffer size");
}

void RunTests()
{
  TestRejectsZeroChannels();
  TestConstructorRejectsOverflow();
  TestResizeRejectsOverflowWithoutChangingSize();
  TestCompactRejectsInvalidSizes();
}

} // namespace

int UnitTestRayTracingChannelBuffer(int argc, char* argv[])
{
  return viskores::cont::testing::Testing::Run(RunTests, argc, argv);
}
