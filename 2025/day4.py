import sys

grid = []



def countNeighbours(row, col):
    row -= 1
    col -= 1
    count = 0
    for i in range(3):
        for j in range(3):
            if row + i in range(len(grid)) and col + j in range(len(grid[0])) and grid[row + i][col + j] == '@':
                count += 1
    
    if grid[row + 1][col + 1] == '@':
        count -= 1
    
    return count


while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')
    # ==========================================================

    lineArray = []
    for char in line:
        lineArray.append(char)

    grid.append(lineArray)


count = 0
removedRoll = True

while removedRoll:
    removedRoll = False
    for i in range(len(grid)):
        for j in range(len(grid[0])):
            if grid[i][j] == '@' and countNeighbours(i, j) < 4:
                count += 1
                print(i, j)
                grid[i][j] = '.'
                removedRoll = True


print(count)