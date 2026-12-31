module.exports = {
  display: {
    notifications: true,
    offendingContent: true,
    rulesSummary: false,
    shortStats: true,
    verbose: false,
  },
  rules: [
    {
      message: 'Unfinished work? Open an issue if it has to wait.',
      nonBlocking: true,
      regex: /(?:FIXME|TODO)/,
    },
    {
      message: 'Conflict markers are left in the code.',
      regex: /^[<>|=]{4,}/m,
    },
    {
      message: 'Commit stopped: this content is marked as not to be committed.',
      regex: /do[\s]not[\s]commit/i,
    },
  ],
};
