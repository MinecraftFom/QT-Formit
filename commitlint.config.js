// @ts-check
/**
 * FOrMit commit message lint rules.
 *
 * The conventions are documented in docs/COMMIT_CONVENTION.md (Chinese).
 * Enforced format:  <type>(<scope>): <subject>
 *
 * Base configuration: @commitlint/config-conventional (Conventional Commits).
 * Only deliberate deviations / explicit pins from the base are listed here.
 */

/** @type {import('@commitlint/types').UserConfig} */
module.exports = {
    extends: ['@commitlint/config-conventional'],

    rules: {
        // The team's primary types (documented in docs/COMMIT_CONVENTION.md):
        // feat / fix / docs / chore / ci / refactor / test / build.
        // perf / revert / style remain accepted per the Conventional Commits
        // standard, matching the config-conventional default.
        'type-enum': [
            2,
            'always',
            [
                'build',
                'chore',
                'ci',
                'docs',
                'feat',
                'fix',
                'perf',
                'refactor',
                'revert',
                'style',
                'test',
            ],
        ],

        // Realistic subject casing: reject shouting (ALL CAPS), Start Case and
        // PascalCase, but allow both sentence case ("Fix ...") and lower case
        // ("fix ...") so imperative sentences read naturally either way.
        'subject-case': [2, 'never', ['start-case', 'pascal-case', 'upper-case']],

        // Subject stays short; the header itself may be up to 100 chars
        // because the "type(scope): " prefix eats into the same budget.
        'subject-max-length': [2, 'always', 72],
        'subject-full-stop': [2, 'never', '.'],

        // Scopes mirror the repository's module layout (mapping table in
        // docs/COMMIT_CONVENTION.md). Level 1 = warning only: an unlisted
        // scope never fails a commit, it just nudges the author to check the
        // list and extend it (here + in the doc) when a new module appears.
        'scope-enum': [
            1,
            'always',
            [
                'api',       // network / socket layer (src/api)
                'boot',      // staged startup wizard (src/boot)
                'ci',        // GitHub Actions workflows (.github/)
                'docs',      // documentation (*.md, analysis/ reports)
                'git',       // GitHub API: auth, repo, collaborator (src/git)
                'gui',       // Qt interface (src/gui)
                'logging',   // logging module (src/logging)
                'serialize', // JSON (de)serialization (src/serialize)
                'storage',   // fd-based storage + app data (src/api)
            ],
        ],

        // Body and footer: blank line after the subject, lines wrapped at 100.
        'body-leading-blank': [2, 'always'],
        'body-max-line-length': [2, 'always', 100],
        'footer-leading-blank': [2, 'always'],
        'footer-max-line-length': [2, 'always', 100],
    },
};
