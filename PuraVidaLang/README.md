# PuraVidaLang

PuraVidaLang es un mini lenguaje educativo inspirado en jerga costarricense para la clase de Compiladores e Intérpretes.

## Características soportadas

- Tipos de datos:
  - `numero` (enteros)
  - `texto` (cadenas con comillas)
- Declaración de variables con `pura_vida`
- Impresión en pantalla con `diay`
- Comentarios de línea con `#`

## Estructura del proyecto

```
PuraVidaLang/
├── README.md
├── docs/
│   └── lenguaje.ipynb
├── src/
│   ├── main.c
│   ├── lexer.c
│   ├── lexer.h
│   ├── parser.c
│   ├── parser.h
│   ├── executor.c
│   └── executor.h
├── examples/
│   ├── ejemplo1.pv
│   ├── ok_basico.pv
│   ├── error_no_declarada.pv
│   └── error_sintaxis.pv
└── Makefile
```

## Gramática mínima

- `programa := sentencia*`
- `sentencia := declaracion | impresion | comentario`
- `declaracion := "pura_vida" IDENT "=" literal`
- `impresion := "diay" IDENT`
- `literal := NUMBER | STRING`

## Compilar

```bash
make
```

## Ejecutar

```bash
./puraVida examples/ejemplo1.pv
```

o

```bash
make run
```

## Ejemplo de código

```pv
# lenguaje tico
pura_vida mae = 50
pura_vida saludo = "Pura vida"

diay mae
diay saludo
```

Salida esperada:

```
50
Pura vida
```

## Política semántica

- Si se redeclara una variable, se sobrescribe su valor.
- Si se intenta imprimir una variable no declarada, se reporta error semántico.

## Limitaciones actuales

- Sin `if`
- Sin ciclos (`while`, `for`)
- Sin funciones
- Sin expresiones aritméticas complejas
