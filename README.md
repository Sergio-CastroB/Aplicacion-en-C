# BurgerRun

Aplicación de consola en C que simula un sistema básico de domicilios de comida rápida.

## ¿Qué hace el programa?

Simula el flujo de un pedido a domicilio: el usuario puede ver el menú, agregar productos a un carrito, revisar el total y confirmar su pedido.

**Opciones del menú:**
- Ver menú de productos
- Agregar producto al carrito
- Ver carrito y total
- Confirmar pedido
- Salir

## Conceptos aplicados

- switch: para manejar las opciones del menú
- if / else: para validar entradas del usuario y stock disponible
- while: para mantener el menú activo hasta que el usuario salga
- do...while: para la confirmación del pedido
- for: para recorrer el catálogo y el carrito
- struct:  para agrupar los datos de cada producto y cada ítem del carrito

## ¿Cómo correrlo?

El proyecto se ejecuta desde **GitHub Codespaces**, que ya trae todo lo necesario instalado.

1. Abre el repositorio en GitHub y haz clic en **Code → Codespaces → New Codespace**
2. Cuando cargue, abre la terminal integrada con `` Ctrl + ` ``
3. Compila el programa:
```bash
gcc -Wall -Wextra main.c -o BurgerRun
```
4. Ejecútalo:
```bash
./BurgerRun
```
