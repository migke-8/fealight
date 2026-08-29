# Fealight - A simple 'single' header language as a library implementation

In this language everything is a keratin, a concept that is far more different
than any other type of construct known in normal programming languages.
A keratin in not just a pointer to a c struct, but as a language construct it
acts as a type of definition for a scope, closure, hashmap, list and every
other type of necessity a language can have. All the language implements is a
compiler and a vm, which can be composed in many different ways.

This project does not aim to have the best performance, but a set of tools that
can be composed in many different ways by the programmer. This language is
against any type of restriction such as world wide conforms or set of naming
rules, since everything can be an alias to a keratin, i (migke) do plan to
have some set of features such as:

- features:
    1. minimal compile time borrow checker
    1. dynamic and strong type system
    1. no JIT
    1. register based vm
    1. operators only constructs
    1. anything is just an alias to a value inside a keratin
    1. just one expression per file or anything that returns
    one
    1. everything as an expression
    1. multi paradigm

For this language syntax definition i will not be using anything formal, but
rather a simple set of rules that can be easily comprehended by anyone. For
simplicity i will not be using any type of keyword, just operators.
- core operators:
    - value related:
        - **\<value>** | **\<String>** || **\<Number>** || **\<Bool>** || **\<Keratin>** **\<Unit>**
        - **\<alias>** | name for a \<value>
        - **#\<alias>** | creates private alias
        - = | appends value to a given alias
        - -> | appends a function to a given alias, the
        alias is at the same time the var name and the
        arg name and can works as an way of defining different
        flow paths.
        Ex.:
        ```
        a -> a * a
        ```
        - **& \<alias>** | creates a mutable reference
        - **: \<alias>** | creates a immutable reference
        - **"\<String>"** | creates a string
    - turing complete:
        - \<Bool> ?=> \<Unit> | a loop
        - **\<alias>** = **\<Number>**;**\<Number>**;**\<Number>** => **\<Unit\>** | a loop using the first number as a start index, the second as the end and the last one as the step
        - ? | "if" operator and return value alias
        - : | "else" operator
        - :: | pattern matching start (works together with function defs).
            Ex.:
            ```
            a = 10
            a :: {
                10 -> (println 10)
                2 -> (println 2)
                { ? -> (println "none") }
            }
            ```
        - \{ ? \-\> **\<value\>** \} | lambda (this should be obvious since everything is just an operator or alias, the '?' acts as both an operator and alias at the same time, it is the default return value for a keratin and can be both lazy evaluated or strict evaluated)
        - && | short circuit and boolean op
        - || | short circuit or boolean op
        - ! | not
    - math:
        - \+ | sums up a number
        - \- | subtract a number
        - \* | mult a number
        - / | div a number and gets result
        - % | div a number and gets remainder
        - ** | the same as python
        - // | applies the root operation
    - etc:
        - {} | creates a block of code that is at the
        same time a scope, a function, an array, a closure and hash table.
        a\.ka: a Keratin.
        - () | executes a call to a given alias in a object.
        Ex.: 
        ```
        std = {
            println -> (print "${println}\n")
        }
        (std println "hello, world!")
        ```
        in this case the std object wrapped the std lib function print.
        - \$\{**\<value\>**\} | creates a string builder for a string to then append 
- notes:
    1. the "if" and "else" operators are expressions and
        do not rely on declaring a block of code, if
        you do this, that is the same thing as creating an object
    1. comparison operators are "C-like"
    1. the argument name always have to be specified
        (different from scala or kotlin)
    1. a return value is just anything at the end of the closure

I (migke again) really do not know exactly in which dialect of c this language
will be defined, but probably will be on something between c99 and ISO c for
best hardware compatibility.

- TODO:
    - vm:
        - [X] jump instructions
        - [X] stack instructions
        - [X] branching instructions
        - [X] math instructions
        - [X] boolean operation instructions
        - [ ] heap memory handling instructions
        - [ ] output instructions
        - [ ] input instructions
        - [ ] common super-instructions
- plan:
    For now i do plan to implement just the vm, since the compiler will be
    the hardest part to do so, since it will feature a minimal borrow checker
    or any other type of compile time memory management and many types of
    optimizations, because, like i (migke again again) said, will not implement
    any type of JIT compiler. So for the first item not yet checked i will try
    to implement heap memory instructions, that will be used by the compiler to
    handle memory automatically.

    First part will be defining types for the keratin object and lifetime
    meta-data helpers, to them define the desired instructions for alloc and
    free, so after that i can implement the language object pool to be managed
    and finally implement everything.

    Output and input will be very hard to implement using cross platform ways
    of defining so, because the intention here is to make a POSIX tool that
    only handle files at its base, so no windows support for now.

# TODO
- [X] implement free interpretation in vm
- [X] implement alloc interpretation in vm
