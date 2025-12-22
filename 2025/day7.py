import sys

data = []
numTimelines = 0

memo = {}


while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')

    data.append(list(line))
    # ==========================================================
print(len(data), len(data[0]))

def propagate(row, col):
    '''
    Given a row, col where a | symbol is, perform one time step on it (make one move)
    '''

    # global numTimelines
    
    # Base cases
    if row == len(data) - 1:
        data[row][col] == '.'
        # numTimelines += 1
        return 1
    if data[row + 1][col] == '^' and (row + 1, col) in memo:
        data[row][col] == '.'
        return memo[(row + 1, col)]
    
    # Recursive step
    if data[row + 1][col] == '^':
        ret = 0
        data[row + 1][col - 1] = '|'
        ret += propagate(row + 1, col - 1)
        data[row + 1][col - 1] = '.'

        data[row + 1][col + 1] = '|'
        ret += propagate(row + 1, col + 1)
        data[row + 1][col + 1] = '.'

        memo[(row + 1, col)] = ret
    else:
        data[row + 1][col] = '|'
        ret = propagate(row + 1, col)
        data[row + 1][col] = '.'

    return ret



# PROPAGATE
for i in range(len(data[0])):
    if data[0][i] == 'S':
        data[1][i] = '|'
        answer = propagate(1, i)
        break

print(answer)
