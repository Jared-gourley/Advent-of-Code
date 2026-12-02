import sys


freqs = {}

while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')
    num = int(line)

    # print(num)
    # ==========================================================
    
    if num in freqs:
        freqs[num] = (freqs[num][0] + 1, num)
    else:
        freqs[num] = (1, num)

nums = list(freqs.values())
nums.sort()


    # if freqs[num] > top1[1] and num != top1[0]:
    #     top3 = top2
    #     top2 = top1
    #     top1 = (num, freqs[num])
    # elif freqs[num] > top2[1] and num != top2[0]:
    #     top3 = top2
    #     top2 = (num, freqs[num])
    # elif freqs[num] > top3[1] and num != top3[0]:
    #     top3 = (num, freqs[num])


print(nums[0], nums[1], nums[2])
print(nums[0][1] * nums[1][1] * nums[2][1])
