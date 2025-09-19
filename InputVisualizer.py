from ttp import ttp
import pprint
import matplotlib.pyplot as plt
import numpy as np


def computeAvg(dists, times):
    valids = 0
    avgDist = -1.0
    avgTime = 0
    tempDist = 0.0
    tempTime = 0
    for idx, item in enumerate(dists):
        if dists[idx] > 3.0:
            tempDist += dists[idx]
            tempTime += times[idx]
            valids += 1
    if valids > 0:
        avgDist = tempDist / valids
        avgTime = int(tempTime / valids)
    return avgDist, avgTime


template2 = """
<template results="per_template">
<group>
(d1={{ distance1 }},t1={{ time1 }},d2={{ distance2 }},t2={{ time2 }})
</group>
</template>"""

f = open("logFile.txt", "r", encoding='utf_16_le')
data = f.read()

f.close()

parser = ttp(data, template2)
parser.parse()
res = parser.result(structure="flat_list")

distances1 = []
times1 = []
distances2 = []
times2 = []
counter = 0

for a in res:
    dist = float(a["distance1"])
    distances1.append(dist)
    time = int(a["time1"])
    times1.append(time)
    dist = float(a["distance2"])
    distances2.append(dist)
    time = int(a["time2"])
    times2.append(time)
    counter += 1

x_axis = np.arange(0, counter, 1)

plt.plot(x_axis, distances1, "b", label="Sensor 1", lw="0.4", ms="0.3")
plt.plot(x_axis, distances2, "r", label="Sensor 2", lw="0.4", ms="0.3")
plt.title("Raw values")
plt.legend(loc="upper left")
plt.xlabel("Reading")
plt.ylabel("Distance")
plt.show()


# ------------------ n-Avg Filter -----------------
FILTER_SIZE = 8
filteredDists1 = []
filteredTimes1 = []
filteredDists2 = []
filteredTimes2 = []

# Sensor 1
tempDists = [-1.0] * FILTER_SIZE
tempTimes = [0] * FILTER_SIZE
filterCounter = 0

for idx, dist in enumerate(distances1):
    tempDists[filterCounter % FILTER_SIZE] = distances1[idx]
    tempTimes[filterCounter % FILTER_SIZE] = times1[idx]
    filterCounter += 1
    d, t = computeAvg(tempDists, tempTimes)
    filteredDists1.append(d)
    filteredTimes1.append(t)

# Sensor 2
tempDists = [-1.0] * FILTER_SIZE
tempTimes = [0] * FILTER_SIZE
filterCounter = 0

for idx, dist in enumerate(distances2):
    tempDists[filterCounter % FILTER_SIZE] = distances2[idx]
    tempTimes[filterCounter % FILTER_SIZE] = times2[idx]
    filterCounter += 1
    d, t = computeAvg(tempDists, tempTimes)
    filteredDists2.append(d)
    filteredTimes2.append(t)


plt.plot(x_axis, filteredDists1, "b", label="Sensor 1", lw="0.4", ms="0.3")
plt.plot(x_axis, filteredDists2, "r", label="Sensor 2", lw="0.4", ms="0.3")
plt.title(str(FILTER_SIZE) + "-Filtered values")
plt.legend(loc="upper left")
plt.xlabel("Reading")
plt.ylabel("Distance")
plt.show()

plt.plot(x_axis, filteredTimes1, "b", label="Sensor 1", lw="0.4", ms="0.3")
plt.plot(x_axis, filteredTimes2, "r", label="Sensor 2", lw="0.4", ms="0.3")
plt.title(str(FILTER_SIZE) + "-Filtered times")
plt.legend(loc="upper left")
plt.xlabel("Reading")
plt.ylabel("Time")
plt.show()

for idx, item in enumerate(filteredTimes1):
    print("Index: " + str(idx) + ": " + str(filteredTimes1[idx]) + ", " + str(filteredTimes2[idx]))
