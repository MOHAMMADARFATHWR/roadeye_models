/** @type {import('tailwindcss').Config} */
export default {
  content: [
    "./index.html",
    "./src/**/*.{js,ts,jsx,tsx}",
  ],
  theme: {
    extend: {
      colors: {
        darkbg: '#0b0f19',
        cardbg: '#131b2e',
        accentcyan: '#00f2fe',
        accentblue: '#4facfe',
        dangerred: '#ff2a6d',
        warningamber: '#ffb703',
        successgreen: '#00f5d4'
      }
    },
  },
  plugins: [],
}
