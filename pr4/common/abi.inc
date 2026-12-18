%ifdef WINDOWS_ABI
%define ARG1 rcx
%define ARG2 rdx
%define ARG3 r8
%define ARG4 r9
%define ARG1d ecx
%define ARG2d edx
%define ARG3d r8d
%define ARG4d r9d
%define ARG1b cl
%define ARG2b dl
%define ARG3b r8b
%define ARG4b r9b
%else
%define ARG1 rdi
%define ARG2 rsi
%define ARG3 rdx
%define ARG4 rcx
%define ARG1d edi
%define ARG2d esi
%define ARG3d edx
%define ARG4d ecx
%define ARG1b dil
%define ARG2b sil
%define ARG3b dl
%define ARG4b cl
%endif

%define SHADOW 32

%ifdef MACHO_ABI
%define C_SYMBOL(name) _ %+ name
%else
%define C_SYMBOL(name) name
%endif
