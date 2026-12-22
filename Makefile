.PHONY: clean boot app all

all:boot app

boot:
	$(MAKE) -C boot

app:
	$(MAKE) -C app

clean:
	$(MAKE) -C boot clean
	$(MAKE) -C app clean
