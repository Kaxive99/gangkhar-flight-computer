import csv
import matplotlib.pyplot as plt

times = []
altitudes = []

with open("cmake-build-debug/flight.csv") as file:
    for row in csv.DictReader(file):
        times.append(float(row["time"]))
        altitudes.append(float(row["altitude"]))

plt.plot(times, altitudes)
plt.xlabel("Time [s]")
plt.ylabel("Altitude [m]")
plt.title("Gangkhar simulated flight")
plt.grid()
plt.show()