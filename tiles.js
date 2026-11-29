document.querySelectorAll(".tile img").forEach((image) => {
  const reveal = () => image.classList.add("ready");
  if (image.complete && image.naturalWidth) reveal();
  else image.addEventListener("load", reveal, { once: true });
});

