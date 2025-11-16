import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('results.csv')
fig, axes = plt.subplots(1, 3, figsize=(15, 5))
array_types = df['ArrayType'].unique()
for i, array_type in enumerate(array_types):
    data = df[df['ArrayType'] == array_type]
    for threshold in data['Threshold'].unique():
        subset = data[data['Threshold'] == threshold]
        axes[i].plot(subset['Size'], subset['Time'], label=str(threshold))
    axes[i].set_title(f'{array_type} Arrays')
    axes[i].set_xlabel('Array Size')
    axes[i].set_ylabel('Time (microseconds)')
    axes[i].legend()
plt.tight_layout()
plt.savefig('comparison.png', dpi=300)
plt.show()