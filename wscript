"""Build rules of the watchface, from the default ones of a Pebble application."""

from pathlib import Path

top = '.'
out = 'build'


def options(ctx):
    """Add the SDK's command line options."""
    ctx.load('pebble_sdk')


def configure(ctx):
    """Configure a build for each platform in `targetPlatforms`.

    Platform specific configuration goes after `ctx.load('pebble_sdk')`, with the matching environment set.
    Universal configuration goes before it.
    """
    ctx.load('pebble_sdk')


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
        ctx.pbl_build(source=ctx.path.ant_glob('src/c/**/*.c'), target=app_elf, bin_type='app')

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
