import sys
from multiprocessing import Process, Array

NUM_THREADS = 50

'''
Plan: Pick every pair of corners and try to make a valid rectangle using those corners.
To know if a rectangle is invalid, there must not be any "outside" touching the rectangle 
in any way. To compute this, make a list of all of the "outside" closest to the perimeter,
and for each pair of corners check ALL* of these outside coordinates to make sure they
are not touching or in the rectangle. This is brute force-y, but should guarantee correctness.

* If we sort the "outside" array by either x or y, we only have to check a subset of
the array to be certain if any outside is in the rectangle or not, saving time.
Binary search to find the starting point of this subset of the array
'''

# ..............
# .......#XXX#..
# .......X...X..
# ..#XXXX#...X..
# ..X........X..
# ..#XXXXXX#.X..
# .........X.X..
# .........#X#..
# ..............


corners = []
outside = []

def computeArea(point1, point2):
    width = abs(point1[0] - point2[0]) + 1
    height = abs(point1[1] - point2[1]) + 1
    return width * height

def isTileXInRect(tile, corner1, corner2):
    '''
    Return -1 if tile is too far left, return 1 if tile is too far right
    Return 0 if tile x is inside rect
    '''
    if min(corner1[0], corner2[0]) > tile[0]:
        return -1
    if max(corner1[0], corner2[0]) < tile[0]:
        return 1
    
    return 0


def isTileInRect(tile, corner1, corner2):
    if min(corner1[0], corner2[0]) <= tile[0] <= max(corner1[0], corner2[0]) \
            and min(corner1[1], corner2[1]) <= tile[1] <= max(corner1[1], corner2[1]):
        return True
    return False


def getDirection(tile1, tile2):
    # Return the direction to go from tile1 to tile2 as a unit vector
    if tile1[0] < tile2[0]:
        return (1, 0)
    elif tile1[0] > tile2[0]:
        return (-1, 0)
    elif tile1[1] < tile2[1]:
        return (0, 1)
    elif tile1[1] > tile2[1]:
        return (0, -1)
    else:
        raise Exception("Come on just do better man")

def isBetween(baseTile, tile1, tile2):
    # Check if baseTile has either an x or y value in between tile1 and tile2
    if min(tile1[0], tile2[0]) < baseTile[0] < max(tile1[0], tile2[0]):
        return True
    if min(tile1[1], tile2[1]) < baseTile[1] < max(tile1[1], tile2[1]):
        return True
    return False


while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')
    num1, num2 = line.split(',')

    corners.append((int(num1), int(num2)))
    # ==========================================================


#  ============ Generate all relevant "outside" cell coordinates =======================
# Find most top-left corner to start us off (small x, small y)
numCorners = len(corners)
topLeftCornerIdx = corners.index(min(corners))
currentOutside = (corners[topLeftCornerIdx][0] - 1, corners[topLeftCornerIdx][1] - 1)

cornersTravelled = 0
while cornersTravelled < numCorners:
    curCornerIdx = (topLeftCornerIdx + cornersTravelled) % numCorners
    nextCornerIdx = (topLeftCornerIdx + cornersTravelled + 1) % numCorners

    direction = getDirection(corners[curCornerIdx], corners[nextCornerIdx])

    # Find stoppingTile
    if direction[0] != 0:
        stoppingTile = (corners[nextCornerIdx][0], currentOutside[1])
    else:
        stoppingTile = (currentOutside[0], corners[nextCornerIdx][1])
    # If the next turn goes into the direction of the outside cell, stop one tile before the corner
    # If it turns away from the direction of the outside cell, stop one tile after the corner
    if isBetween(currentOutside, corners[nextCornerIdx], corners[(nextCornerIdx + 1) % numCorners]):
        stoppingTile = (stoppingTile[0] - direction[0], stoppingTile[1] - direction[1])
    else:
        stoppingTile = (stoppingTile[0] + direction[0], stoppingTile[1] + direction[1])

    # We have currentOutside tile and stoppingTile, add all tiles in between to the list
    while currentOutside != stoppingTile:
        outside.append(currentOutside)
        currentOutside = (currentOutside[0] + direction[0], currentOutside[1] + direction[1])

    cornersTravelled += 1
# =====================================================================================

print(f"{outside=}")
outside.sort() # Sorts by x and tiebreaks on y
# print(f"{outside=}")


maxArea = Array('i', range(NUM_THREADS))

def computeMaxArea(threadNum, startIdx, endIdx, areas):
    # For all pairs of corners, compute the rectangle's area if valid
    # The rectangle is valid if there is no outside cells touching or inside the rectangle
    bestArea = 0
    for corner1 in range(startIdx, endIdx):
        for corner2 in range(corner1 + 1, len(corners)):

            lowestPotentialIdx = 999999999999
            # Binary search for the leftmost tile with an x coordinate in the range
            left = 0
            right = len(outside) - 1
            while left <= right:
                mid = (left + right) // 2
                ret = isTileXInRect(outside[mid], corners[corner1], corners[corner2])
                if ret == 0:
                    lowestPotentialIdx = min(lowestPotentialIdx, mid)
                    right = mid - 1
                elif ret == -1:
                    left = mid + 1
                elif ret == 1:
                    right = mid - 1

            # Linearly search this area until the x coordinate becomes infeasible
            valid = True
            potentialIdx = lowestPotentialIdx
            while potentialIdx < len(outside):
                if 0 != isTileXInRect(outside[potentialIdx], corners[corner1], corners[corner2]):
                    break
                if isTileInRect(outside[potentialIdx], corners[corner1], corners[corner2]):
                    valid = False
                    break
                potentialIdx += 1

            if valid:
                curArea = computeArea(corners[corner1], corners[corner2])
                bestArea = max(bestArea, curArea)
                # print(f"Valid rect: {lowestPotentialIdx=}, {potentialIdx=}, {mid=}, {outside[mid]=}, {corner1=}, {corners[corner1]=}, {corners[corner2]=}, {corner2=}, {curArea=}")

    print(bestArea)
    areas[threadNum] = bestArea


threads = []
for threadNum in range(NUM_THREADS):
    arguments = (threadNum, int((threadNum / NUM_THREADS) * len(corners)), int(((threadNum + 1) / NUM_THREADS) * len(corners)), maxArea)
    threads.append(Process(target=computeMaxArea, args=arguments))

for thread in threads:
    thread.start()

for thread in threads:
    thread.join()

for area in maxArea:
    print(area, end=' ')
print()
print(max(maxArea))
