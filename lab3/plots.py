import numpy as np
import pandas as pd
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

df = pd.read_csv('results.csv', sep=r'\s+', encoding='utf-16')

df['Type'] = df['Type'].str.strip()
df['Algorithm'] = df['Algorithm'].str.strip()
for col in ('Comparisons', 'Copies', 'Size'):
    df[col] = pd.to_numeric(df[col], errors='coerce')

algorithms = ['BubbleSort', 'CombSort', 'HeapSort']
colors = {'BubbleSort': 'tab:red', 'CombSort': 'tab:blue', 'HeapSort': 'tab:green'}
theory = {
    'BubbleSort': lambda n: n.astype(float) ** 2,          
    'CombSort':   lambda n: n.astype(float) * np.log2(n.astype(float)),  
    'HeapSort':   lambda n: n.astype(float) * np.log2(n.astype(float)),  
}

scales = {}
for algo in algorithms:
    sub = df[(df['Algorithm'] == algo) & (df['Type'] == 'Random')].sort_values('Size')
    n_last = sub['Size'].iloc[-1]
    c_last = sub['Comparisons'].iloc[-1]
    scales[algo] = c_last / theory[algo](np.array([n_last], dtype=float))[0]

for sort_type in ('Random', 'Sorted', 'Reversed'):
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))
    for algo in algorithms:
        sub = df[(df['Algorithm'] == algo) & (df['Type'] == sort_type)].sort_values('Size')
        n = sub['Size'].to_numpy()

        axes[0].plot(n, sub['Comparisons'], 'o-', color=colors[algo], label=algo)
        axes[1].plot(n, sub['Copies'],      'o-', color=colors[algo], label=algo)

        axes[0].plot(n, scales[algo] * theory[algo](n), '--',
                     color=colors[algo], alpha=0.6)

    axes[0].set_title(f'Comparisons — {sort_type}')
    axes[1].set_title(f'Copies — {sort_type}')
    for ax in axes:
        ax.set_xlabel('n (array size)')
        ax.set_ylabel('count')
        ax.grid(True)
        ax.legend()

    fig.suptitle(f'{sort_type} input')
    fig.tight_layout()
    fig.savefig(f'{sort_type.lower()}.png', dpi=150)
    plt.close(fig)

print('Готово: random.png, sorted.png, reversed.png')