ARGUMENTS.setdefault("api_version", "4.7")
ARGUMENTS.setdefault("build_profile", File("build_profile.json").abspath)

env = SConscript("godot-cpp/SConstruct")
env.Append(CPPPATH=["src/"])
libary = env.SharedLibrary(
    "demo/addons/nothing/bin/libnothing{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
    source=Glob("src/*.cpp"),
)
Default(libary)
