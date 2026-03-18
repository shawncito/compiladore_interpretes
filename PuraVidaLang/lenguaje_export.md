# PuraVidaLang

## Portada y objetivo
PuraVidaLang es un mini lenguaje educativo para la clase de Compiladores e Intérpretes. Su objetivo es demostrar análisis léxico, análisis sintáctico y ejecución básica en C, usando una temática inspirada en la jerga costarricense.

## Alcance y limitaciones

Este lenguaje **solo** incluye lo visto en clase hasta la fecha:
- Tipos de datos (`numero`, `texto`)
- Identificadores de variables
- Impresión en pantalla
- Comentarios

No incluye estructuras complejas como `if`, `while`, funciones ni arreglos.

## Definición de tokens

El lexer reconoce estos tokens:
- `TOKEN_KEYWORD` para `pura_vida`
- `TOKEN_PRINT` para `diay`
- `TOKEN_IDENTIFIER` para nombres de variables
- `TOKEN_NUMBER` para enteros
- `TOKEN_STRING` para texto entre comillas
- `TOKEN_EQUALS` para `=`
- `TOKEN_COMMENT` para líneas que inician con `#`
- `TOKEN_NEWLINE` para fin de línea
- `TOKEN_EOF` para fin de archivo

## Tipos de datos

1. `numero`: enteros como `0`, `25`, `-7`.
2. `texto`: cadenas entre comillas dobles, por ejemplo `"Hola mae"`.

Ejemplo:
```
pura_vida edad = 25
pura_vida nombre = "Mae"
```

## Identificadores

Reglas:
- Empiezan con letra o `_`
- Luego pueden llevar letras, números o `_`
- Sin espacios
- No pueden ser palabras reservadas (`pura_vida`, `diay`)

Válidos: `mae`, `mopri2`, `guila_nombre`
Inválidos: `2mae`, `mi mae`, `diay`

## Comentarios

Una línea que inicia con `#` se ignora completamente.

Ejemplo:
```
# esto es un comentario
```

## Gramática formal

```
programa    := sentencia*
sentencia   := declaracion | impresion | comentario
declaracion := "pura_vida" IDENT "=" literal
impresion   := "diay" IDENT
literal     := NUMBER | STRING
```

## Semántica de ejecución

- Las variables se guardan en una tabla de símbolos.
- Si se redeclara una variable, su valor se sobrescribe.
- `diay` imprime el valor de una variable existente.
- Si una variable no existe, se lanza error semántico con número de línea.

## Ejemplos válidos

```
# ejemplo tico
pura_vida mae = 100
pura_vida nombre = "Tico"

diay mae
diay nombre
```

Salida:
```
100
Tico
```

## Ejemplos con error

1. Variable no declarada:
```
pura_vida mae = 10
diay mopri
```
Error esperado: variable `mopri` no declarada.

2. Error de sintaxis:
```
pura_vida mae 10
```
Error esperado: falta `=` en la declaración.

## Instrucciones de compilación y ejecución

Compilar:
```bash
make
```

Ejecutar ejemplo principal:
```bash
./puraVida examples/ejemplo1.pv
```

## Tabla de palabras clave

| Palabra | Significado |
|---|---|
| `pura_vida` | declarar variable |
| `diay` | imprimir |
| `mae` | ejemplo de identificador válido (no reservado) |
| `#` | comentario |

## Conclusiones

PuraVidaLang cumple con los requisitos del proyecto de forma simple y clara. Demuestra cómo definir reglas de lenguaje, tokenizar, parsear y ejecutar instrucciones básicas, manteniendo un alcance realista para el nivel actual del curso.

