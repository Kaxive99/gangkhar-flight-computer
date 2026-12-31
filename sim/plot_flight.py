import csv
import matplotlib.pyplot as plt

times = []
altitudes = []
measured_altitudes = []

with open("cmake-build-debug/flight.csv") as file:
    for row in csv.DictReader(file, skipinitialspace=True):
        times.append(float(row["time"]))
        altitudes.append(float(row["altitude"]))
        measured_altitudes.append(float(row["measured_altitude"]))

plt.plot(times, measured_altitudes, label="Measured by rocket")
plt.plot(times, altitudes, label="Real")
plt.xlabel("Time [s]")
plt.ylabel("Altitude [m]")
plt.title("Gangkhar simulated flight")
plt.legend()
plt.grid()
plt.show()