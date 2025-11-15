import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

df = pd.read_excel('data.xlsx')

x = df.iloc[:, 0]
y1 = df.iloc[:, 1]
y2 = df.iloc[:, 2]

exact_area = 0.25 * np.pi + 1.25 * np.arcsin(0.8) - 1

deviation_wide = np.abs(y1 - exact_area) / exact_area
deviation_narrow = np.abs(y2 - exact_area) / exact_area



plt.figure(figsize=(10, 6))

plt.plot(x, deviation_wide, linewidth=1.3,label='Широкая область')
plt.plot(x, deviation_narrow,  linewidth=1.3,  label='Узкая область')

plt.axhline(y=0.01, color='black', linewidth=1.3,           label='Целевая точность 0.01')
plt.xlabel('Количество точек')
plt.ylabel('Относительное отклонение')
plt.legend()
plt.grid(True, alpha=0.3)



plt.xticks(np.arange(min(x), max(x) + 1, (max(x) - min(x)) / 15))
plt.yticks(np.arange(min(min(deviation_wide), min(deviation_narrow)), max(max(deviation_wide), max(deviation_narrow)) + 0.01,
                    (max(max(deviation_wide), max(deviation_narrow)) - min(min(deviation_wide), min(deviation_narrow))) /20))

plt.tight_layout()
plt.show()