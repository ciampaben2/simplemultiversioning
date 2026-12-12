SMV is a tool made with C++20 to allow simple and easy multiversioning of C/C++
functions when compiling on a GCC-compatible compiler on MinGW-w64.

The motivation for this project was that GCC's target_clones attribute is not
available on MinGW-w64. The use of target_clones is by far the easiest way to
multiversion functions in C++.

The solution I made is a lot less elegant, and may incurr a small runtime
performance penalty, but does successfully perform runtime CPU feature
detection and dispatch a suitable function.

How to use:
    Follow along in the example directory.

    The core element of SMV is the JSON config file, typically named smv.json.
    Here are the field descriptions:
        input_source_path:
            the path of the C++ source file you want to multiversion. This file
            will unfortunately have to be modified slightly to work with this
            tool, see later.
        function_sigs:
            A list of objects that describe function signatures, this should
            contain the signatures of every function in the input file.

            namespaces:
                A list of namespaces describing the function's location,
                starting at global scope and working its way inward.
            return_type:
                The return type of the function to multiversion.
            name:
                The function's actual name, excluding namespaces of course.
            param_list:
                The parenthesis-enclosed list of parameters for the function.
                Parameters can be named or unnamed.
            suffix:
                Any suffixes attached to the function's declaration which
                appear after the parameter list, like "noexcept" for example.
        versions:
            A list of objects that describe each version you'd like to make.

            version_name:
                A simple name for the version. The name doesn't matter, but
                make it something that makes sense.
            obj_file_path:
                Expected path of the object file output by the compiler when
                compiling this file for this version. This is used to help
                check if the compiler worked or not.
            compile_cmd:
                The command to run when compiling the file for this version.
                You must define a macro SMV_NAME as the same value as
                version_name. Remember to pass the flags to your compiler which
                enable the instruction set extensions you plan on using.
            support_flag:
                The flag which is passed to GCC's __builtin_cpu_supports
                function to check for runtime instruction set extension
                support. Check GCC's documentation for your desired flags.
            support_macro:
                The macro which, when defined, indicates compile-time support
                for the instruction set extension, eliminating the need for
                a runtime check. Check GCC's documentation for your desired
                macro.
        output_header_path:
            The output path of the header which SMV will generate for you. It
            will have the same exact usage as the original file you provided to
            SMV (the input_source_path).
        output_source_path:
            The output path of the source file which SMV will generate for you.
            It contains the implementations of the function dispatch pointers
            declared in the output header.
        includes:
            A list of files to be included in both the output header and output
            source, like <vector> if the functions take std::vectors as
            parameters for example.
    
    Command line usage:
        smv <path_to_config_file>
    
    See example/src/math.cpp. This is the original file written by the user,
    which will be multiversioned.
        
    You may notice that the function names are all defined by macros. This is
    necessary because when SMV compiles various versions of this file, it needs
    to rename the functions so the names don't collide. In this case, instead
    of having four compiled functions (named add, sub, mul, and div), there
    will be twelve (named avx_add, sse_add, scalar_add, avx sub, sse_sub,
    scalar_sub, and so on). This is why SMV_NAME had to be defined in the
    compile commands in the JSON configuration file. Make sure these new names
    do not collide with any other functions in your program, as they must have
    external linkage to work properly.

What happens at runtime:
    Build the example, then see the generated example/src/smv_math.cpp.

    At startup, flag variables in smv::suppport are initialized with
    results from compile-time or runtime CPU support checks.
    Then, the const function dispatch pointers are initialized with ternary
    statements according to the values in smv::support.

    At this point, the function pointers are ready to be called. Upon every
    call, the pointers are implicitly dereferenced, adding a small amount of
    overhead.

Dependencies:
    Winsock2
    Boost Libraries

Notes:
    This program gets flagged by my antivirus software, and I had to add it to
    a whitelist.