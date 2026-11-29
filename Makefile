check:
	cd asm-arm/expression-64 && make test LINARO_SYSROOT_AARCH64=/usr/aarch64-linux-gnu
	cd asm-arm/memaccess-64 && make test LINARO_SYSROOT_AARCH64=/usr/aarch64-linux-gnu
	cd asm-x86/arrays-64 && make test
	cd asm-x86/basics-64 && make test
	cd exec/exec-gcc && make test
	cd exec/exec-python && make test
	cd files-io/print-list-posix && make test
	cd files-io/read-filter-write && make test
	cd files-io/sort-file-contents && make test
	cd fork/proc-count-words && make test
	cd fork/proc-print-numbers && make test
	cd mmap/find-substrings-in-file && make test
	cd mmap/print-list-using-mmap && make test
	cd mmap/swap-file-mem-allocator && make test
	cd pipe/connect-2-processes && make test
	cd pipe/launch && make test
	cd signals/count-sigint && make test
	cd signals/do-actions && make test
	cd socket/tcp-client && make test
	cd syscall/copy-stream && make test
	cd syscall/copy-stream-asm && make test
	cd syscall/hello-world && make test
	cd syscall/reverse-print-lines && make test
	cd texts/file-list-summ-size && make test
	cd texts/normalize-path && make test