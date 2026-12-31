// Same commit format as the STeaMi libraries (arduino-steami-lib,
// micropython-steami-lib): English, a capital letter and a final period.
// Example: "fix(samples): Keep the I2C scan away from the reserved addresses."
module.exports = {
  extends: ['@commitlint/config-conventional'],
  parserPreset: {
    parserOpts: {
      issuePrefixes: ['#'],
    },
  },
  // commitlint does not look at the case of a subject that starts with a symbol: without this rule,
  // "fix: :bug: text." would pass.
  plugins: [
    {
      rules: {
        'subject-no-emoji': ({ subject }) => [
          !/(^|\s):[a-z0-9_+-]+:(\s|$)|\p{Extended_Pictographic}/u.test(subject || ''),
          'subject must not hold an emoji',
        ],
      },
    },
  ],
  rules: {
    'subject-no-emoji': [2, 'always'],
    'subject-case': [2, 'always', ['sentence-case']],
    'subject-full-stop': [2, 'always', '.'],
    'header-max-length': [2, 'always', 78],
    'scope-enum': [2, 'always', ['samples', 'common', 'cmake', 'target', 'scripts', 'tests', 'ci', 'docs', 'deps']],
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
        'tooling',
      ],
    ],
    'body-max-line-length': [1, 'always', 100],
  },
};
