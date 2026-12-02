import sys

data = sys.stdin.read().split()
it = iter(data)

n = int(next(it))
lista = []
for i in range(n):
    lista.append(int(next(it)))

print(f'Datos originales de la stdin:\n{data}')
print(f'Datos procesados:\nn: {n} -> Lista: {lista}')