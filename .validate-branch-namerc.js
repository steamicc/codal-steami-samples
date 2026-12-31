module.exports = {
  pattern: '^(main)$|^(feat|fix|docs|tooling|ci|test|style|chore|refactor)\/([a-z0-9]+-)*[a-z0-9]+$',
  errorMsg:
    'This branch name does not follow the conventions (<type>/<kebab-case>). Rename it with `git branch -m <current-name> <new-name>`.',
};
