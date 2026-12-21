import numpy as np

# =====================================================================
# 1. Configurable parameters (must exactly match STM32CubeMX / register settings)
# =====================================================================
SINC_ORDER = 2           # Filter order (FORD), range 1~5
FOSR = 64                # Filter oversampling ratio (decimation rate), range 1~1024
IOSR = 2                 # Integrator oversampling ratio, range 1~256
RIGHT_SHIFT = 0          # Right shift bits (RightBitShift)
SIGNED_24BIT = True      # Whether to clamp to signed 24-bit range

# =====================================================================
# 2. Test input data (16-bit signed integers, range -32768 ~ 32767)
#    [IMPORTANT] Each final output requires FOSR * IOSR input samples.
#    For example: to get 10 outputs, provide 10 * FOSR * IOSR samples.
# =====================================================================
num_outputs = 5                    # Number of output samples desired
input_length = num_outputs * FOSR * IOSR

# Constant 1000 is used here as an example (easy to verify with the theoretical formula)
test_input = [
 0x00,0x55,0x00,0x55,0x00,0x55,0x00,0x55,0x00,0x55,0x55,0x55,0xb5,0xaa,0xaa,0xaa,0xaa,0xaa,0x55,0x55,0x55,0xd5,0x56,0x55,0xab,0xaa,0x55,0x56,0x55,0xab,0xaa,0x55
,0x00,0xaa,0x00,0x5a,0x00,0x55,0x00,0xaa,0x00,0x56,0x55,0xb5,0xaa,0xaa,0x55,0x55,0xad,0xaa,0x5a,0x55,0xad,0xaa,0x56,0x55,0xab,0xaa,0x55,0x56,0x55,0xab,0xaa,0x55
,0x00,0xaa,0x00,0x55,0x00,0x6a,0x00,0xab,0x00,0x55,0xab,0x6a,0x55,0xab,0x5a,0xd5,0xaa,0x56,0xb5,0xaa,0x55,0xad,0x5a,0xd5,0xaa,0x55,0xad,0x56,0x55,0xab,0xaa,0x55
,0x00,0xb5,0x00,0x55,0x00,0x56,0x00,0x6a,0x00,0xaa,0x55,0xab,0x56,0xad,0x5a,0xad,0x5a,0xb5,0x6a,0xd5,0xaa,0xd5,0xaa,0x55,0xab,0x56,0xab,0x56,0x55,0xab,0xaa,0x55
,0x00,0xab,0x00,0xad,0x00,0xad,0x00,0xad,0x00,0xad,0x5a,0xad,0x5a,0xad,0x5a,0xad,0x5a,0xad,0x5a,0xad,0x5a,0xad,0x5a,0xad,0x5a,0xad,0x5a,0x56,0x55,0xab,0xaa,0x55
,0x00,0x5a,0x00,0x5a,0x00,0x5a,0x00,0x5a,0x00,0x5a,0xb5,0x5a,0xb5,0x6a,0xb5,0x6a,0xd5,0x6a,0xd5,0xaa,0xd5,0xaa,0x55,0xab,0x56,0xab,0x56,0x56,0x55,0xab,0xaa,0x55
,0x00,0x5a,0x00,0x6a,0x00,0xaa,0x00,0xab,0x00,0xad,0x5a,0xb5,0x6a,0xd5,0xaa,0x56,0xad,0x6a,0xd5,0xaa,0x55,0xad,0x6a,0xd5,0xaa,0x56,0xb5,0x56,0x55,0xab,0xaa,0x55
,0x00,0x55,0x00,0x6a,0x00,0xab,0x00,0x55,0x00,0x6a,0x55,0xab,0x6a,0x55,0xad,0xaa,0x56,0xd5,0xaa,0x6a,0x55,0xad,0xaa,0x5a,0x55,0xad,0xaa,0x56,0x55,0xab,0xaa,0x55
,0x00,0x55,0x00,0xaa,0x00,0x55,0x00,0xb5,0x00,0xaa,0x56,0x55,0x55,0xab,0xaa,0xaa,0x5a,0x55,0x55,0x55,0xb5,0xaa,0xaa,0xaa,0xaa,0x5a,0x55,0x56,0x55,0xab,0xaa,0x55
,0x00,0x55,0x00,0x55,0x00,0x55,0x00,0xab,0x00,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0x54,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x95,0xaa,0x56,0x55,0xab,0xaa,0x55
,0x00,0xaa,0x00,0x4a,0x00,0x55,0x00,0xa5,0x00,0xaa,0x2a,0x55,0x55,0x95,0xaa,0xaa,0x4a,0x55,0x55,0xaa,0xaa,0x52,0x55,0xa5,0xaa,0x4a,0x55,0x56,0x55,0xab,0xaa,0x55
,0x00,0xaa,0x00,0x55,0x00,0xaa,0x00,0x55,0x00,0x4a,0x55,0xa9,0x2a,0x55,0xa5,0x2a,0x55,0xa5,0x2a,0x55,0xa9,0x2a,0x55,0xa9,0x52,0x95,0xaa,0x56,0x55,0xab,0xaa,0x55
]

# You can also replace it with a custom sequence:
# test_input = [0, 100, -50, 200, ... ]   # Length must be = num_outputs * FOSR * IOSR

# =====================================================================
# 3. Sinc^N filter function (stage 1, decimation factor FOSR)
# =====================================================================
def sinc_filter(samples, M, order):
    """
    samples : input sample sequence (int16 range or larger)
    M       : decimation factor FOSR
    order   : filter order 1~5
    return  : list of filtered intermediate results (one output per M inputs)
    """
    x = np.array(samples, dtype=np.int64)   # high-precision accumulation to prevent overflow
    integrators = [0] * order
    combs = [0] * order
    mid = []

    for n in range(len(x)):
        # integrator chain
        integrators[0] += x[n]
        for k in range(1, order):
            integrators[k] += integrators[k-1]

        # decimation: output once every M samples
        if (n + 1) % M == 0:
            stage = integrators[-1]

            # comb chain (differentiators)
            for k in range(order):
                stage, combs[k] = stage - combs[k], stage

            mid.append(stage)

    return mid

# =====================================================================
# 4. Integrator function (stage 2, decimation factor IOSR, behaves as Sinc^1 sum)
# =====================================================================
def integrator_sum(mid_samples, iosr):
    """
    mid_samples : list of intermediate results from the filter
    iosr        : integrator oversampling ratio (sum several intermediate results into one final output)
    return      : list of integrated results (one output per iosr intermediate results)
    """
    output = []
    acc = 0
    count = 0

    for val in mid_samples:
        acc += val
        count += 1
        if count == iosr:
            output.append(acc)
            acc = 0
            count = 0

    # If the number of intermediate samples is not a multiple of iosr, the remainder is discarded (matches hardware behavior)
    return output

# =====================================================================
# 5. Post-processing: right shift + 24-bit clamping
# =====================================================================
def post_process(samples, rshift, signed_24bit):
    result = []
    for val in samples:
        val >>= rshift
        if signed_24bit:
            max_val = (1 << 23) - 1   #  8388607
            min_val = -(1 << 23)      # -8388608
            val = max(min(val, max_val), min_val)
        result.append(int(val))
    return result

# =====================================================================
# 6. Main processing pipeline
# =====================================================================
print("=== DFSDM 并行输入模式模拟器 ===")
print(f"滤波器阶数: Sinc^{SINC_ORDER}")
print(f"FOSR = {FOSR},  IOSR = {IOSR}")
print(f"总抽取率 = {FOSR * IOSR}")
print(f"输入样本总数: {len(test_input)}")
print(f"预期最终输出样本数: {len(test_input) // (FOSR * IOSR)}")

# Stage 1: Sinc^N filtering
mid_seq = sinc_filter(test_input, FOSR, SINC_ORDER)
print(f"滤波器中间输出样本数: {len(mid_seq)}")

# Stage 2: integrator sum
integrated = integrator_sum(mid_seq, IOSR)
print(f"积分器输出样本数: {len(integrated)}")

# Post-processing
final_output = post_process(integrated, RIGHT_SHIFT, SIGNED_24BIT)

print(f"\n最终 PCM 输出（24bit 有符号）前 {min(10, len(final_output))} 个:")
for i, val in enumerate(final_output[:10]):
    print(f"  Output[{i:3d}] = {val:10d}  (0x{val & 0xFFFFFF:06X})")

# =====================================================================
# 7. Theoretical verification (accurate only when input is constant)
# =====================================================================
if len(set(test_input)) == 1:
    const_val = test_input[0]
    # Filter DC gain: (FOSR ^ order)
    filter_gain = FOSR ** SINC_ORDER
    # Integrator sum gain: IOSR
    integrator_gain = IOSR
    # Total raw output (before right shift)
    raw_out = const_val * filter_gain * integrator_gain
    # After right shift
    shifted = raw_out >> RIGHT_SHIFT
    # Clamp
    if SIGNED_24BIT:
        max_val = (1 << 23) - 1
        min_val = -(1 << 23)
        shifted = max(min(shifted, max_val), min_val)
    print(f"\n【常数输入理论验证】")
    print(f"输入常数 = {const_val}")
    print(f"滤波器增益 = {filter_gain}")
    print(f"积分器增益 = {integrator_gain}")
    print(f"右移前 = {raw_out}")
    print(f"右移 {RIGHT_SHIFT} 位后 = {raw_out >> RIGHT_SHIFT}")
    print(f"限幅到 24 位后 = {shifted}")
    if final_output and final_output[0] == shifted:
        print("✅ 第一个输出与理论计算完全一致")
    else:
        print("❌ 输出与理论计算不符，请检查参数或输入长度是否为 FOSR*IOSR 的整数倍")