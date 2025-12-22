import sys


dialNum = 50
count0 = 0


while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')

    direction = line[0]
    num = int(line[1:])
    # ==========================================================

    if direction == 'L' and dialNum == 0:
        count0 -= 1 # edge case, dont overcount

    if direction == 'L':
        # print('yay')
        dialNum -= num
    else:
        dialNum += num
    
    # didn't want to look up how modulo on negative numbers works
    while (dialNum < 0 or dialNum > 99):
        if dialNum < 0:
            dialNum += 100
            count0 += 1
        if dialNum > 99:
            dialNum -= 100
            count0 += 1
    
    
    if direction == 'L' and dialNum == 0:
        count0 += 1 # edge case


print(count0)

