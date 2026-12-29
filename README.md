# soilang

Soilang is a low-level, C-like programming language that aims to remain minimal while providing programmers with direct control over their software. It takes inspiration from other programming languages such as Odin and Jai.

I am not developing this language in the hopes that a large number of people will adopt it, but rather to build something that I personally enjoy programming in and that others may enjoy as well.

The aim is to keep the language as minimalistic as possible while providing enough low-level utilities for programmers to build software without unnecessary abstractions or dependencies.

## Passion for this project

This project came from two different things that inspired me to pursue the idea of developing my own programming language.

The first was the Theory of Computing course I took during the Fall 2026 semester. The course covered concepts such as regular languages, context-free languages, automata and Turing machines. This got me thinking about how these concepts could be applied to the implementation of a programming language, which is where my interest in compiler development began.

The other source of inspiration was watching Jonathan Blow, a game developer who is currently developing the Jai programming language. His discussions about programming, software development and building projects out of personal interest encouraged me to start working on something that I thought was interesting, regardless of how complicated it might become.

I expect that some of my initial implementations will be flawed. However, part of the purpose of this project is to understand why certain implementations work better than others, learn how programming languages and compilers are developed, and continuously improve my own implementation.

## Why a language?

I often found myself switching between languages such as Rust, Zig, C++, Odin and C. Each language has features that I enjoy, but none completely matches what I personally want from a programming language.

I also wanted to build something that I could understand from the ground up, including its syntax, memory management, compilation process and underlying implementation.

For example, I like Zig's approach to explicit allocators, although I personally find passing allocators between functions somewhat inconvenient. This may simply be a result of my limited experience with Zig, but it is something I would like to explore differently.

Rust has an excellent package management ecosystem, but its borrow checker and syntax can feel restrictive for the type of programming I enjoy.

Odin is particularly close to what I am looking for, especially with its context-based allocator handling and bundled `vendor` libraries.

One direction I would eventually like to explore is developing a graphics library with customizable interfaces. The idea is to allow programmers to use default implementations of certain functions or provide their own implementations through a proposed `overwrite` feature.

However, these features will come much later. My current priority is developing the foundations of the language and understanding the different stages of compilation.

## Current development

Soilang is currently in the early stages of compiler development.

The compiler is being written in C, with initial work focused on:

- Lexical analysis and token generation.
- Keyword, identifier, literal and operator recognition.
- Source line and column tracking.
- Dynamic token storage and memory management.

## Development goals

The planned stages of compiler development include:

- [ ] Complete lexical analysis.
- [ ] Implement parsing and abstract syntax tree generation.
- [ ] Implement semantic analysis and type checking.
- [ ] Design an intermediate representation.
- [ ] Implement intermediate representation optimizations.
- [ ] Generate architecture-specific assembly.
- [ ] Produce executable programs using an assembler and linker.
- [ ] Develop a minimal standard library.
- [ ] Explore additional language features and graphics utilities.

These goals may change as I learn more about compiler design and discover better approaches to implementing the language.

I hope this project can eventually be useful to other programmers, particularly those who are interested in developing their own programming languages for the first time.

## Acknowledgements

The development of Soilang has been inspired by Jonathan Blow's Jai programming language and his publicly available compiler development videos and demonstrations.

I have also used [Sharir's open-source Jai compiler implementation](https://github.com/Sharir/jai) as a reference while learning about compiler implementation and design.

## License

Soilang is licensed under the MIT License. See the `LICENSE` file for details.
