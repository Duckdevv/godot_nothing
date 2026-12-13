# Nothing

A node for Godot 4.7 that does nothing.

It does not take scripts, children, names, groups, signals or a new type.
You can delete it. That is the only feature.

## Install

Download `nothing-addon.zip` from Releases, extract it into your project folder and restart Godot.

## Build

```
git clone -b 10.0.0-stable https://github.com/godotengine/godot-cpp
scons target=template_debug
scons target=template_release
```

## Known stuff

- If Nothing is the scene root, it ignores children because there is nowhere to send them.
- Ctrl+Z after adding a child to it may print an error.

## Roadmap

Nothing.
