/** @type {import('tailwindcss').Config} */
module.exports = {
  content: ["./src/**/*.{astro,html,js,ts,tsx}"],
  theme: {
    extend: {
      colors: {
        background: "var(--color-background)",
        panel: "var(--color-panel)",
        line: "var(--color-line)",
        softline: "var(--color-softline)",
        text: "var(--color-text)",
        muted: "var(--color-muted)",
        aqua: "var(--color-aqua)",
      },
      fontFamily: {
        display: [
          "Orbitron",
          "Space Grotesk",
          "ui-sans-serif",
          "system-ui",
          "sans-serif",
        ],
        sans: [
          "Space Grotesk",
          "ui-sans-serif",
          "system-ui",
          "-apple-system",
          "BlinkMacSystemFont",
          "sans-serif",
        ],
      },
      maxWidth: {
        shell: "1600px",
      },
    },
  },
  plugins: [],
};