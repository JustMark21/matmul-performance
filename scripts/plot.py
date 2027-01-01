import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("results/orders.csv", names =["order", "n", "seconds", "gflops"])

plt.bar(data["order"], data["gflops"])
plt.xlabel("Loop order")
plt.ylabel("GFLOP/s")
plt.savefig("results/orders.png")
