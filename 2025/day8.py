import sys
from unionfind import unionfind


def computeDistance(box1, box2):
    # Ranking of distances does not change but is computationally faster to not sqrt
    return (box1[0] - box2[0]) ** 2 + (box1[1] - box2[1]) ** 2 + (box1[2] - box2[2]) ** 2


boxes = []

while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')
    num1, num2, num3 = line.split(',')

    boxes.append((int(num1), int(num2), int(num3)))
    # ==========================================================


uf = unionfind(len(boxes))

# Brute force compute all distance pairs
pairwiseDists = []
for box1 in range(len(boxes)):
    for box2 in range(box1 + 1, len(boxes)):
        dist = computeDistance(boxes[box1], boxes[box2])
        pairwiseDists.append((dist, box1, box2))

pairwiseDists.sort()

# Keep connecting boxes until we only have one circuit left
numCircuits = len(boxes)
for pair in range(len(pairwiseDists)):
    _, box1, box2 = pairwiseDists[pair]
    if uf.issame(box1, box2):
        continue

    uf.unite(box1, box2)
    numCircuits -= 1

    if numCircuits == 1:
        finalAnswer = boxes[box1][0] * boxes[box2][0]
        print(finalAnswer)
        break
