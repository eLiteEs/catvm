# CatVM
Kernel-level virtual machine for programming languages.

Basically: reads a binary file as a grub module and runs its commands.

Not basically: a compiler of a custom programming language outputs a file with different opcodes that CatVM can read on this kernel. It lets you write an OS in basically any language that can compile code to this instruction set. Then the compiled file is imported as a grub module to the iso so then the kernel can read it and CatVM run it.

It uses a lot of code from RanaOS, so it might not work very well.

## License
You can read the GNU GPL v3 at the [LICENSE](LICENSE) file.

