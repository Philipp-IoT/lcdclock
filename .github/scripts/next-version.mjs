/**
 * Determine which release a merge into main would trigger.
 *
 * Runs the same commit analysis as semantic-release for all commits since the
 * latest release. semantic-release itself refuses to run for pull requests.
 *
 * Writes a Markdown report to the file given as first argument.
 */
import { execFileSync } from "node:child_process";
import { readFileSync, writeFileSync } from "node:fs";
import { analyzeCommits } from "@semantic-release/commit-analyzer";

const git = (...args) => execFileSync("git", args, { encoding: "utf8" }).trim();

const REPORTS = {
    major: { alert: "CAUTION", title: "🔴 MAJOR release" },
    minor: { alert: "IMPORTANT", title: "🟣 MINOR release" },
    patch: { alert: "TIP", title: "🟢 PATCH release" },
    none: { alert: "NOTE", title: "⚪ No release" },
};

function bump(version, type) {
    const [major, minor, patch] = version.split(".").map(Number);
    switch (type) {
        case "major":
            return `${major + 1}.0.0`;
        case "minor":
            return `${major}.${minor + 1}.0`;
        case "patch":
            return `${major}.${minor}.${patch + 1}`;
        default:
            return version;
    }
}

// The analyzer has to be configured in the same way as for the release
const plugin = JSON.parse(readFileSync(".releaserc", "utf8"))
    .plugins.find((entry) => [entry].flat()[0] === "@semantic-release/commit-analyzer");
const pluginConfig = Array.isArray(plugin) ? (plugin[1] ?? {}) : {};

const tag = git("describe", "--tags", "--abbrev=0", "--match", "v[0-9]*.[0-9]*.[0-9]*");
const commits = git("log", "-z", "--format=%H%n%B", `${tag}..HEAD`)
    .split("\0")
    .filter(Boolean)
    .map((entry) => {
        const [hash, ...message] = entry.split("\n");
        return { hash, message: message.join("\n").trim() };
    })
    .filter(({ message }) => !/\[skip release\]|\[release skip\]/i.test(message));

const type = (await analyzeCommits(pluginConfig, { cwd: process.cwd(), commits, logger: console })) ?? "none";
const current = tag.slice(1);
const { alert, title } = REPORTS[type];
const effect = type === "none"
    ? `Merging does not publish a release, the version stays at \`${current}\`.`
    : `Merging publishes \`${current}\` → \`${bump(current, type)}\`.`;

const report = `> [!${alert}]\n> ## ${title}\n> ${effect}\n`;
writeFileSync(process.argv[2], report);
console.log(report);
