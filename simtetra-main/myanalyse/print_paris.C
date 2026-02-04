void print_paris(const char* fname) {
  TFile *f = TFile::Open(fname);
  if (!f || f->IsZombie()) { printf("Failed to open %s\n", fname); return; }
  TTree *t = (TTree*)f->Get("ParisEdep");
  if (!t) { printf("No ParisEdep tree in %s\n", fname); f->Close(); return; }
  t->Print();
  f->Close();
}
