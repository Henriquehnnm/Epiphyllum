import { defineConfig } from 'astro/config';
import tailwind from '@astrojs/tailwind';

// https://astro.build/config
export default defineConfig({
  site: 'https://henriquehnnm.github.io',
  integrations: [tailwind()],
});