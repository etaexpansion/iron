# Iron

An alternative `rustc` implementation written in C.

## Should You Use This Yet?

No. Not yet. *Definitely* not yet, and maybe never. This project is an
experiment that will probably fail miserably.

## The Experiment

How fast, exactly, can we make Rust build? 

- What happens if you borrow from the 
[Carbon](https://github.com/carbon-language/carbon-lang) team's designs for a
faster lexer/parser and use a flat *abstract syntax buffer* instead of an
abstract syntax tree?
- What happens if instead of 3 separate IRs, your frontend just uses a single
one?
- What happens if your frontend is written in such a way that your LSP can simply 
*reuse* your code? That way, you wouldn't need to maintain two separate parsers!
- What if you don't use LLVM and instead own code generation yourself for the
backends you wish to maintain? Indeed, what if instead of optimizing for the
fastest binaries out of the box, you optimized for a slightly different target:
*the engineer's ability to predict and control performance?*
- What if you didn't shell out to an external linker and instead handled all of
it in the compiler's process?

Iron is an experiment to answer these questions.

## Thank You

I am deeply, deeply grateful for the hard work of the Rust Project, the Rust 
Foundation, and the many engineers who have contributed to the language. Rust
is an amazing tool, and my hope is that the ideas from this project (if any prove
valuable) will help make the official compiler even better.
