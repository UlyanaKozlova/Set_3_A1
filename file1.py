import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

df = pd.read_excel('data.xlsx')

x = df.iloc[:, 0]
y1 = df.iloc[:, 1]
y2 = df.iloc[:, 2]

plt.figure(figsize=(10, 6))

plt.plot(x, y1, label='Широкая область', linewidth=1.3 )
plt.plot(x, y2, label='Узкая область', linewidth=1.3)


line_value = 0.25 * np.pi + 1.25 * np.arcsin(0.8) - 1
plt.axhline(y=line_value, color='black',  linewidth=1.3,
            label='Реальная площадь')



plt.xlabel('Количество случайно сгенерированных точек N')
plt.ylabel('Площадь')
plt.legend()
plt.grid(True, alpha=0.3)

plt.xticks(np.arange(min(x), max(x) + 1, (max(x) - min(x)) / 15))
plt.yticks(np.arange(min(min(y1), min(y2)), max(max(y1), max(y2)) + 0.01,
                    (max(max(y1), max(y2)) - min(min(y1), min(y2))) /20))


plt.tight_layout()
plt.show()