"""Build rules of the watchface, from the default ones of a Pebble application."""

from pathlib import Path

top = '.'
"""waf's source directory."""
out = 'build'
"""waf's build directory."""

# Keep in sync with SET_COMPILER_WARNING_FLAGS in `cmake/compiler-utils.cmake`: when changing one list, change the other.
# Left out here, as the SDK itself fails them: -Werror=missing-include-dirs and -Werror=pedantic.
WARNING_FLAGS = [
    '-Werror=all',
    '-Werror=cast-align=strict',
    '-Werror=conversion',
    '-Werror=duplicated-branches',
    '-Werror=duplicated-cond',
    '-Werror=extra',
    '-Werror=float-equal',
    '-Werror=format-security',
    '-Werror=format=2',
    '-Werror=logical-op',
    '-Werror=nonnull',
    '-Werror=null-dereference',
    '-Werror=shadow',
    '-Werror=sign-conversion',
    '-Werror=switch',
    '-Werror=unused',
    '-Werror=unused-const-variable',
    '-Werror=unused-function',
    '-Werror=unused-local-typedefs',
    '-Werror=unused-parameter',
    '-Werror=unused-result',
    '-Werror=unused-variable',
    '-Werror=useless-cast',
    '-Werror=write-strings',
]
"""Compiler flags added to every platform."""


def options(ctx):
    """Add the SDK's command line options."""
    ctx.load('pebble_sdk')


def configure(ctx):
    """Configure a build for each platform in `targetPlatforms`.

    Platform specific configuration goes after `ctx.load('pebble_sdk')`, with the matching environment set.
    Universal configuration goes before it.
    """
    ctx.load('pebble_sdk')
    for platform in ctx.env.TARGET_PLATFORMS:
        ctx.all_envs[platform].append_value('CFLAGS', WARNING_FLAGS)


def build(ctx):
    """Build each platform's binaries and bundle them into the .pbw."""
    ctx.load('pebble_sdk')

    build_worker = Path('worker_src').exists()
    binaries = []

    cached_env = ctx.env
    for platform in ctx.env.TARGET_PLATFORMS:
        ctx.env = ctx.all_envs[platform]
        ctx.set_group(ctx.env.PLATFORM_NAME)
        app_elf = f'{ctx.env.BUILD_DIR}/pebble-app.elf'
        ctx.pbl_build(source=ctx.path.ant_glob('src/c/**/*.c'), target=app_elf, bin_type='app', includes=['src/c'])

        if build_worker:
            worker_elf = f'{ctx.env.BUILD_DIR}/pebble-worker.elf'
            binaries.append({'platform': platform, 'app_elf': app_elf, 'worker_elf': worker_elf})
            ctx.pbl_build(source=ctx.path.ant_glob('worker_src/c/**/*.c'), target=worker_elf, bin_type='worker')
        else:
            binaries.append({'platform': platform, 'app_elf': app_elf})
    ctx.env = cached_env

    ctx.set_group('bundle')
    ctx.pbl_bundle(
        binaries=binaries,
        js=ctx.path.ant_glob(['src/pkjs/**/*.js', 'src/pkjs/**/*.json', 'src/common/**/*.js']),
        js_entry_file='src/pkjs/index.js',
    )
