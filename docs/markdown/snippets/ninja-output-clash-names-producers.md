## Output clashes name both producers

When two build statements would produce the same Ninja output, the error
now names the inputs of both producers. A common cause is `generator()`
inputs with the same name in different directories, whose outputs land in
the same private directory; the message points to `preserve_path_from`,
which keeps those outputs apart.
